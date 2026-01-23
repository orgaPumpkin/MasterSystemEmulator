#include "gui/video.h"
#include "vdp/vdp.h"
#include "gui/gui.h"
#define WIDTH 256
#define HEIGHT 192
#define COLOR_SCALE 85

SDL_Window* sdl_window = NULL;
SDL_Renderer* sdl_renderer = NULL;
SDL_Texture* screen_texture = NULL;
float main_scale = 3.0f;

void init_video()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return;
    // Decide GL+GLSL versions
#if __APPLE__
    // GL 3.2 Core + GLSL 150
    const char* glsl_version = "#version 150";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG); // Always required on Mac
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
#else
    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 130";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
#endif

    // and prepare OpenGL stuff
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengl");
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_DisplayMode current;
    SDL_GetCurrentDisplayMode(0, &current);
    float ddpi, hdpi, vdpi;
    if (SDL_GetDisplayDPI(0, &ddpi, &hdpi, &vdpi) == 0)
        main_scale = ddpi / 96.0f * 3;
    else
        main_scale = 3.0f;
    SDL_WindowFlags window_flags = (SDL_WindowFlags)(SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_SHOWN);
    sdl_window = SDL_CreateWindow("MasterSystemEmulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, (int)(WIDTH * main_scale), (int)(HEIGHT * main_scale), window_flags);
    if (!sdl_window)
    {
        SDL_Quit();
        return;
    }

    SDL_GLContext gl_context = SDL_GL_CreateContext(sdl_window);
    SDL_GL_SetSwapInterval(1);  // enable vsync



    // renderer
    sdl_renderer = SDL_CreateRenderer(sdl_window, -1, SDL_RENDERER_ACCELERATED);
    if (!sdl_renderer)
    {
        SDL_DestroyWindow(sdl_window);
        SDL_Quit();
        return;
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
    sdl_running = 1;
}

void yield_video()
{
    if (!sdl_running) return;
    static bool full_screen = false;
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT) sdl_running = 0;
        else if (event.type == SDL_KEYDOWN & event.key.keysym.sym == SDLK_F11)
        {
            full_screen = !full_screen;
            if (full_screen) SDL_SetWindowFullscreen(sdl_window, SDL_WINDOW_FULLSCREEN_DESKTOP);
            else SDL_SetWindowFullscreen(sdl_window, 0);
        }
    }
}

void cleanup_video()
{
    if (!sdl_running) return;
    SDL_DestroyRenderer(sdl_renderer);
    SDL_DestroyWindow(sdl_window);
    SDL_Quit();
}

void refresh_screen()
{
    void* format = NULL;
    int access = 0;

    SDL_LockTexture(screen_texture, NULL, &format, &access);

    uint32_t* dst = (uint32_t*)format;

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

