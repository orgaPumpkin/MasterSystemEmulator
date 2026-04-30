#include "psg/psg.h"
#include "gui/menu.h"
#include <SDL_audio.h>

#define SOUND_CLOCK_DIVIDER 16

psg_t psg;
SDL_AudioDeviceID device_id;
// input: whether to open and start SDL audio output
// output: initializes PSG registers and audio device
void init_psg(bool open_audio_device)
{
    psg.volume[0] = 0xF;
    psg.tone[0] = 0xFF;
    psg.volume[1] = 0xF;
    psg.tone[1] = 0;
    psg.volume[2] = 0xF;
    psg.tone[2] = 0;
    psg.volume[3] = 0xF;
    psg.noise = 0;

    for (int i = 0; i < 4; i++)
    {
        psg.output[i] = 0;
        psg.counter[i] = 0;
    }

    psg.noise_lfsr = 0x8000; // lsf initial state
    psg.counter[3] = 0x10; // initial noise counter

    if (open_audio_device) {
        SDL_AudioSpec spec = {0};
        spec.freq = CYCLES_PER_SECOND/SOUND_CLOCK_DIVIDER;
        spec.format = AUDIO_S16SYS;
        spec.channels = 1;
        spec.samples = 1024;
        device_id = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);

        SDL_PauseAudioDevice(device_id, 0); // start audio
    }
}

// input: PSG latch command byte
// output: updates channel latch state and low register bits
void latch_command(byte command)
{
    psg.latch_channel = (command >> 5) & 0x3;   // get channel from bits 5 and 6
    psg.latch_volume = (command >> 4) & 0x1;

    if (psg.latch_volume) {
        psg.volume[psg.latch_channel] = command & 0x0F; // set 4 volume bits
    } else {
        if (psg.latch_channel == 3) {
            psg.noise = command & 0x0F; // set noise bits
            psg.noise_lfsr  = 0x8000; // reset noise lfsr
        } else {
            // set 4 lower bits of tone
            psg.tone[psg.latch_channel] = (psg.tone[psg.latch_channel] & 0xFFF0) | (command & 0x000F);
        }
    }
}

// input: PSG data command byte
// output: updates latched channel's register data
void data_command(byte command)
{
    if (psg.latch_volume) {
        psg.volume[psg.latch_channel] = command & 0x0F; // set 4 volume bits
    } else {
        if (psg.latch_channel == 3) {
            psg.noise = command & 0x0F; // set noise bits
            psg.noise_lfsr  = 0x8000; // reset noise lfsr
        } else {
            // set 6 upper bits of tone
            psg.tone[psg.latch_channel] = (psg.tone[psg.latch_channel] & 0x000F) | ((command & 0x3F) << 4);
        }
    }
}

// input: raw PSG command byte
// output: handles the command
void send_psg_command(byte command)
{
    if (command & 0x80) latch_command(command);
    else data_command(command);
}


// output: advances the noise LFSR and updates noise channel output bit
static void clock_noise_lfsr()
{
    byte type = (psg.noise >> 2) & 0x1;
    word feedback;

    // white noise
    if (type) {
        // xor tap at bits 0 and 3
        feedback = (psg.noise_lfsr & 0x0001) ^ ((psg.noise_lfsr >> 3) & 0x0001);
    // periodic noise
    } else {
        // tap only bit 0
        feedback = psg.noise_lfsr & 0x0001;
    }

    psg.noise_lfsr = (psg.noise_lfsr >> 1) | (feedback << 15);
    psg.output[3] = psg.noise_lfsr & 0x0001;
}



// output: mixes PSG channel outputs and queues one audio sample
void psg_output()
{
    word output = 0;

    for (int i = 0; i < 3; i++) {
        if (psg.output[i]) {
            output += 0xF - psg.volume[i];  // output is inverted, 0 volume is max output and 0xF is silence
        } else {
            output -= 0xF - psg.volume[i];
        }
    }

    // noise channel
    if (psg.output[3]) {
        output += (0xF - psg.volume[3]) * 2;
    }

    output *= 0x1000 / 0x3F; // scale output to 16 bits
    // make sound
    SDL_QueueAudio(device_id, &output, sizeof(output));
}

// output: advances PSG clocks and produces sound
void generate_sound()
{
    if (!use_sound) return;
    static byte divider = 0;

    // sound runs on a clock that's divided by 16
    if (++divider == SOUND_CLOCK_DIVIDER) {
        divider = 0;

        // sound channels
        for (int i = 0; i < 3; i++) {
            if (psg.counter[i] == 0) {
                psg.output[i] = !psg.output[i]; // flip output when counter reaches 0
                psg.counter[i] = psg.tone[i];
            } else {
                psg.counter[i]--;
            }
        }

        // noise channel
        byte nf = psg.noise & 0x03; // noise frequency bits
        if (nf == 3)
        {
            // noise frequency tied to tone channel 2
            static byte prev_ch2 = 0;
            // detect channel 2 output flip
            if (psg.output[2] == 0 && prev_ch2 == 1) clock_noise_lfsr();
            prev_ch2 = psg.output[2];
        }
        else
        {
            // fixed divider
            word dividers[3] = { 0x10, 0x20, 0x40 };

            if (psg.counter[3] == 0)
            {
                clock_noise_lfsr();
                psg.counter[3] = dividers[nf];
            }
            psg.counter[3]--;
        }

        // produce sound output
        psg_output();
    }
}
