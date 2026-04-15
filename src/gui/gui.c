#include "gui/gui.h"
#include "gui/video.h"
#include "gui/debug/trace.h"
#include "gui/debug/registers.h"
#include "gui/debug/ram.h"

int sdl_running = 0;
SDL_Window *window = NULL;
ImVec4 clearColor = {0,0,0,0};
SDL_GLContext gl_context = NULL;
ImGuiIO* ioptr = NULL;
bool main_menu = true;

// input: RGBA byte components
// output: returns n cimgui color with normalized float channels
ImVec4 get_color_vector(byte R, byte G, byte B, byte A)
{
    return (ImVec4) {
            R / 255.0f,
            G / 255.0f,
            B / 255.0f,
            A / 255.0f
    };
}

const char* GL_GLGS_Init()
{
#if __APPLE__
    // GL 3.2 Core + GLSL 150
    const char* glsl_version = "#version 150";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG); // Always required on Mac
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
    return glsl_version;
#else
    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 130";
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    return glsl_version;
#endif
}

void init_opengl()
{
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengl");
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_DisplayMode current;
    SDL_GetCurrentDisplayMode(0, &current);
}

// output: initializes the main GUI window with cimgui
void init_gui()
{
#ifdef _WIN32
    SetProcessDPIAware();
#endif

    // choose GL+GLSL versions
    const char* glsl_version = GL_GLGS_Init();

    // initialize openGL
    init_opengl();

    float main_scale1 = ImGui_ImplSDL2_GetContentScaleForDisplay(0);
    SDL_WindowFlags window_flags = (SDL_WindowFlags)(SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    window = SDL_CreateWindow("MasterSystemEmulator", 1000 * main_scale1, SDL_WINDOWPOS_CENTERED, (int)(820 * main_scale1), (int)(730 * main_scale1), window_flags);

    if (window == NULL)
    {
        SDL_Log("Failed to create window: %s", SDL_GetError());
        return;
    }
    SDL_Surface* logo = SDL_LoadBMP("assets/logo.bmp");
    if (logo)
    {
        SDL_SetWindowIcon(window, logo);
        SDL_FreeSurface(logo);
    }

    gl_context = SDL_GL_CreateContext(window);
    SDL_GL_SetSwapInterval(1);  // enable vsync

  // setup imgui
    igCreateContext(NULL);
    ioptr = igGetIO();
#ifdef IMGUI_HAS_DOCK
  ioptr->ConfigFlags |= ImGuiConfigFlags_DockingEnable;           // Enable Docking
  ioptr->ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;         // Enable Multi-Viewport / Platform Windows
#endif

    ImFontAtlas_AddFontFromFileTTF(ioptr->Fonts, "assets/IBMPlexMono-Medium.ttf", 19.0f , NULL, NULL);


    ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init(glsl_version);

    igStyleColorsDark(NULL);
    sdl_running = 1;
}

// output: polls GUI events and renders one UI frame
void yield_gui()
{
    // show video
    yield_video();

    static byte debug = 0;
    // update debug windows once per 4 frames for efficiency
    if (debug == 0 || is_stopped) {
        // start imgui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        igNewFrame();

        if (!main_menu)
        {
            render_cpu_regs();
            render_vdp_regs();
            render_trace();
            render_ram_dump();
        } else {
            render_main_menu();
        }


        // render
        igRender();
        igEndFrame();
        SDL_GL_MakeCurrent(window, gl_context);
        glViewport(0, 0, (int)ioptr->DisplaySize.x, (int)ioptr->DisplaySize.y);
        glClearColor(clearColor.x, clearColor.y, clearColor.z, clearColor.w);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(igGetDrawData());
#ifdef IMGUI_HAS_DOCK
        if (ioptr->ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {
            SDL_Window* backup_current_window = SDL_GL_GetCurrentWindow();
            SDL_GLContext backup_current_context = SDL_GL_GetCurrentContext();
            igUpdatePlatformWindows();
            igRenderPlatformWindowsDefault(NULL,NULL);
            SDL_GL_MakeCurrent(backup_current_window, backup_current_context);
        }
#endif
        SDL_GL_SwapWindow(window);
    }
    debug++;
    debug %= 4;
}


// output: releases GUI resources
void cleanup_gui()
{
    cleanup_video();
    menu_cleanup();
}