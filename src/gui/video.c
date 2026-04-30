#include "gui/video.h"
#include "vdp/vdp.h"
#include "gui/gui.h"
#include "cpu/flags.h"
#include "gui/keyboard.h"
#include "ports/ports.h"
#include "psg/psg.h"

#define WIDTH 256
#define HEIGHT 192
#define COLOR_SCALE 85

SDL_Window* sdl_window = NULL;
SDL_Renderer* sdl_renderer = NULL;
SDL_Texture* screen_texture = NULL;
float main_scale = 3.0f;

// output: initializes the video window, renderer and frame texture
void init_video()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) return;
    main_scale = ImGui_ImplSDL2_GetContentScaleForDisplay(0) * 3;
    SDL_WindowFlags window_flags = (SDL_WindowFlags)(SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_SHOWN);
    sdl_window = SDL_CreateWindow("Video Output", 30 * main_scale, SDL_WINDOWPOS_CENTERED, (int)(WIDTH * main_scale), (int)(HEIGHT * main_scale), window_flags);
    if (!sdl_window)
    {
        SDL_Quit();
        return;
    }

    // renderer
    sdl_renderer = SDL_CreateRenderer(sdl_window, -1, SDL_RENDERER_ACCELERATED);
    SDL_RenderSetVSync(sdl_renderer, 0);
    if (!sdl_renderer)
    {
        SDL_DestroyWindow(sdl_window);
        SDL_Quit();
        return;
    }

    SDL_Surface* logo = SDL_LoadBMP("assets/logo.bmp");
    if (logo)
    {
        SDL_SetWindowIcon(sdl_window, logo);
        SDL_FreeSurface(logo);
    }

    screen_texture = SDL_CreateTexture(
            sdl_renderer,
            SDL_PIXELFORMAT_RGB888,
            SDL_TEXTUREACCESS_STREAMING,
            WIDTH,
            HEIGHT
    );

    // set render logic for up scaling
    SDL_RenderSetLogicalSize(sdl_renderer, WIDTH, HEIGHT);
}

// output: handles SDL events for the video output
void yield_video()
{
    if (!sdl_running) return;
    static bool full_screen = false;
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        // handle imGUI events
        ImGui_ImplSDL2_ProcessEvent(&event);

        if (event.type == SDL_WINDOWEVENT)
        {
            if (event.window.event == SDL_WINDOWEVENT_RESIZED || event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
            {
                SDL_RenderClear(sdl_renderer);
                SDL_RenderPresent(sdl_renderer);
            }
        }

        if (event.type == SDL_QUIT || (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE)) sdl_running = 0;
        else if (event.type == SDL_KEYDOWN)
        {
            // handle fullscreen toggle
            SDL_Scancode* kb = get_keybinds();
            if (event.key.keysym.sym == SDLK_F11)
            {
                SDL_RenderClear(sdl_renderer);
                SDL_RenderPresent(sdl_renderer);
                full_screen = !full_screen;
                if (full_screen) SDL_SetWindowFullscreen(sdl_window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                else SDL_SetWindowFullscreen(sdl_window, 0);
            }
            // handle hard reset
            else if (event.key.keysym.scancode == kb[KEY_HARD_RESET])
            {
                if (ROM_type == items[0]) {
                    init_mem(bios_path, rom_path, NULL);
                    get_ports()->memory_enables = 0b11001011; // Enable I/O, RAM and card
                } else {
                    init_mem(bios_path, NULL, rom_path);
                    get_ports()->memory_enables = 0b10101011; // Enable I/O, RAM and cartridge
                }
                if (use_bios) get_ports()->memory_enables = 0b11100011; // Enable I/O, RAM and BIOS
                init_cpu();
                init_vdp();
                init_ports();
                init_psg(false);
                SDL_RenderClear(sdl_renderer);
                SDL_RenderPresent(sdl_renderer);
                step_over = true;
            }
        }
    }
}

// output: closes video renderer and window resources
void cleanup_video()
{
    if (!sdl_running) return;
    SDL_DestroyRenderer(sdl_renderer);
    SDL_DestroyWindow(sdl_window);
    SDL_Quit();
}

// output: converts video_data into pixels and renders it
void refresh_screen()
{
    void* format = NULL;
    int access = 0;

    SDL_LockTexture(screen_texture, NULL, &format, &access);

    uint32_t* dst = (uint32_t*)format;

    if (!dst)    {
        SDL_UnlockTexture(screen_texture);
        return;
    }

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            video_data_t pixel = video_data[y][x];

            uint8_t r = pixel.RR * COLOR_SCALE;
            uint8_t g = pixel.GG * COLOR_SCALE;
            uint8_t b = pixel.BB * COLOR_SCALE;

            dst[y * (access / 4) + x] = (r << 16) | (g << 8) | b;
        }
    }

    SDL_UnlockTexture(screen_texture);

    SDL_RenderCopy(sdl_renderer, screen_texture, NULL, NULL);
    SDL_RenderPresent(sdl_renderer);
}


// output: draws and presents the current VDP scanline
void refresh_line()
{
    if (vdp.v_counter > HEIGHT) return;

    for (int x = 0; x < WIDTH; x++)
    {
        video_data_t pixel = video_data[vdp.v_counter][x];

        // scale colors from 0-3 to 0-255
        byte r = pixel.RR * COLOR_SCALE;
        byte g = pixel.GG * COLOR_SCALE;
        byte b = pixel.BB * COLOR_SCALE;

        SDL_SetRenderDrawColor(sdl_renderer, r, g, b, 255);
        SDL_RenderDrawPoint(sdl_renderer, x, vdp.v_counter);
    }

    SDL_RenderPresent(sdl_renderer);
}