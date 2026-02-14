#include "psg/psg.h"

#include <SDL_audio.h>
#include <SDL.h>

psg_t psg;
SDL_AudioDeviceID device_id;
// SDL_AudioStream *stream;
void init_psg()
{
    psg.volume[0] = 0xF;
    psg.tone[0] = 0;
    psg.volume[1] = 0xF;
    psg.tone[1] = 0;
    psg.volume[2] = 0xF;
    psg.tone[2] = 0;
    psg.volume[3] = 0xF;
    psg.noise = 0;


    SDL_AudioSpec spec = {0};
    spec.freq = 3579540/16;
    spec.format = AUDIO_S16SYS;
    spec.channels = 1;
    spec.samples = 1024;
    device_id = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);

    SDL_PauseAudioDevice(device_id, 0); // start audio
}

void latch_command(byte command)
{
    psg.latch_channel = (command >> 5) & 0x3;   // get channel from bits 5 and 6
    psg.latch_volume = (command >> 4) & 0x1;

    if (psg.latch_volume) {
        psg.volume[psg.latch_channel] = command & 0x0F; // set 4 volume bits
    } else {
        if (psg.latch_channel == 3) {
            psg.noise = command & 0x0F; // set noise bits
        } else {
            // set 4 lower bits of tone
            psg.tone[psg.latch_channel] = (psg.tone[psg.latch_channel] & 0xFFF0) | (command & 0x000F);
        }
    }
}

void data_command(byte command)
{
    if (psg.latch_volume) {
        psg.volume[psg.latch_channel] = command & 0x0F; // set 4 volume bits
    } else {
        if (psg.latch_channel == 3) {
            psg.noise = command & 0x0F; // set noise bits
        } else {
            // set 6 upper bits of tone
            psg.tone[psg.latch_channel] = (psg.tone[psg.latch_channel] & 0x000F) | ((command & 0x3F) << 4);
        }
    }
}

void send_psg_command(byte command)
{
    if (command & 0x80) {
        latch_command(command);
    } else {
        data_command(command);
    }
}

void psg_output()
{
    word output = 0;

    for (int i = 0; i < 4; i++) {
        if (psg.output[i]) {
            output += 0xF - psg.volume[i];  // output is inverted, 0 volume is max output and 0xF is silence
        } else {
            output -= 0xF - psg.volume[i];
        }
    }
    output *= 0x1000 / 0x3F; // scale output to 16 bits
    // make sound
    SDL_QueueAudio(device_id, &output, sizeof(output));
}

void generate_sound()
{
    static byte divider = 0;

    if (++divider == 16) {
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

        // TODO: noise channel

        // produce sound output
        psg_output();
    }
}
