#include "gui/debug/trace.h"
#include "SDL.h"

SDL_Window* trace_win;
void open_trace()
{
    trace_win = SDL_CreateWindow("Instruction Trace",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,400, 600,SDL_WINDOW_SHOWN);
    if (!trace_win)
    {
        SDL_Quit();
        return;
    }

}

