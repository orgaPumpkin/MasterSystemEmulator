#include "gui/gui.h"

#include "SDL.h"

SDL_Window* sdl_window = NULL;
SDL_Renderer* sdl_renderer = NULL;
int sdl_running = 0;

void init_win()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) return;
    sdl_window = SDL_CreateWindow("MasterSystemEmulator",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,640, 480,SDL_WINDOW_SHOWN);
    if (!sdl_window)
    {
        SDL_Quit();
        return;
    }

    sdl_renderer = SDL_CreateRenderer(sdl_window, -1, SDL_RENDERER_ACCELERATED);
    if (!sdl_renderer)
    {
        SDL_DestroyWindow(sdl_window);
        SDL_Quit();
        return;
    }

    sdl_running = 1;
}

void sdl_event_poll(Uint8 r, Uint8 g, Uint8 b)
{
    if (!sdl_running) return;
    SDL_Event event;
    while (SDL_PollEvent(&event))
        if (event.type == SDL_QUIT) sdl_running = 0;

    SDL_SetRenderDrawColor(sdl_renderer, r, g, b, 255);
    SDL_RenderClear(sdl_renderer);
    SDL_RenderPresent(sdl_renderer);
}


void sdl_cleanup()
{
    if (!sdl_running) return;
    SDL_DestroyRenderer(sdl_renderer);
    SDL_DestroyWindow(sdl_window);
    SDL_Quit();
}