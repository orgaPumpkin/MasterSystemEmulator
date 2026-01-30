cmake_minimum_required(VERSION 3.27.8)
project(MasterSystemEmulator C CXX)
set(CMAKE_C_STANDARD 11)

set(CIMGUI_PATH ${CMAKE_SOURCE_DIR}/libraries/cimgui)
set(BAKENDS_FOLDER ${CIMGUI_PATH}/imgui/backends/)
set(TABLES_SOURCE ${CIMGUI_PATH}/imgui/imgui_tables.cpp)
include_directories(${CIMGUI_PATH}/imgui)
include_directories(${CIMGUI_PATH})

set(IMGUI_SOURCES
        ${CIMGUI_PATH}/cimgui.cpp
        ${CIMGUI_PATH}/imgui/imgui.cpp
        ${CIMGUI_PATH}/imgui/imgui_draw.cpp
        ${CIMGUI_PATH}/imgui/imgui_demo.cpp
        ${CIMGUI_PATH}/imgui/imgui_widgets.cpp
        ${TABLES_SOURCE}
)

set(IMGUI_SOURCES_sdl)
set(IMGUI_LIBRARIES)

add_compile_definitions("IMGUI_IMPL_OPENGL_LOADER_GL3W")

#optional adding freetype
option(IMGUI_FREETYPE "add Freetype2" OFF)

if(IMGUI_FREETYPE)
    FIND_PACKAGE(freetype REQUIRED PATHS ${FREETYPE_PATH})
    list(APPEND IMGUI_LIBRARIES freetype)
    list(APPEND IMGUI_SOURCES ${CIMGUI_PATH}/imgui/misc/freetype/imgui_freetype.cpp)
    add_definitions("-DCIMGUI_FREETYPE=1")
endif(IMGUI_FREETYPE)

#opengl3
list(APPEND IMGUI_SOURCES ${BAKENDS_FOLDER}imgui_impl_opengl3.cpp)
include_directories(${CIMGUI_PATH}/imgui/examples/libs/gl3w)
if(WIN32)
    list(APPEND IMGUI_LIBRARIES opengl32)
else(WIN32)#Unix
    list(APPEND IMGUI_LIBRARIES GL)
endif(WIN32)

list(APPEND IMGUI_SOURCES ${BAKENDS_FOLDER}imgui_impl_sdl2.cpp)
include(FetchContent)
Set(FETCHCONTENT_QUIET FALSE)

FetchContent_Declare(
        SDL2
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-2.30.12
        #GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
#FetchContent_MakeAvailable(SDL2)
FetchContent_GetProperties(SDL2)
if (NOT sdl2_POPULATED)
    set(FETCHCONTENT_QUIET NO)
    FetchContent_Populate(SDL2)
    set(SDL_TEST OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
    add_subdirectory(${sdl2_SOURCE_DIR} ${sdl2_BINARY_DIR})
endif()
include_directories(${SDL2_SOURCE_DIR}/include)

#if dynamic SDL2 then install
install(TARGETS SDL2 RUNTIME DESTINATION ${CMAKE_CURRENT_BINARY_DIR}
        LIBRARY DESTINATION ${CMAKE_CURRENT_BINARY_DIR}
)

add_library(cimgui_sdl SHARED ${IMGUI_SOURCES})
target_compile_definitions(cimgui_sdl PUBLIC "-DIMGUI_DISABLE_OBSOLETE_FUNCTIONS=1")
if (WIN32)
    target_compile_definitions(cimgui_sdl PUBLIC "-DIMGUI_IMPL_API=extern \"C\" __declspec\(dllexport\)")
else(WIN32)
    target_compile_definitions(cimgui_sdl PUBLIC "-DIMGUI_IMPL_API=extern \"C\" ")
endif(WIN32)
target_link_libraries(cimgui_sdl ${IMGUI_LIBRARIES} SDL2)


include_directories(${CMAKE_SOURCE_DIR}/include)

add_executable(MasterSystemEmulator
        src/main.c
        include/ports/ports.h
        src/ports/ports.c
        include/vdp/vdp_commands.h
        src/cpu/cpu.c
        include/cpu/cpu.h
        src/cpu/tables.c
        include/cpu/tables.h
        include/types.h
        include/cpu/handlers.h
        src/cpu/handlers.c
        include/memory/memory.h
        src/memory/memory.c
        src/cpu/decoders.c
        include/cpu/decoders.h
        include/vdp/vdp.h
        src/vdp/vdp.c
        include/vdp/vram.h
        src/vdp/vram.c
        src/cpu/helpers.c
        include/gui/gui.h
        src/gui/gui.c
        include/gui/keyboard.h
        src/gui/keyboard.c
        src/vdp/vdp_commands.c
        include/cpu/interrupts.h
        src/cpu/interrupts.c
        src/gui/Debug/trace.c
        include/gui/debug/trace.h
        src/gui/video.c
        include/gui/video.h
        src/gui/Debug/registers.c
        include/gui/debug/registers.h
        include/gui/debug/ram.h
        src/gui/Debug/ram.c
        src/cpu/flags.c
        include/cpu/flags.h)

target_compile_definitions(MasterSystemEmulator PUBLIC -DCIMGUI_USE_OPENGL3 -DCIMGUI_USE_SDL2)
if (MINGW)
    target_link_options(MasterSystemEmulator PRIVATE "-mconsole")
endif()
target_link_libraries(MasterSystemEmulator SDL2 cimgui_sdl)

add_custom_command(TARGET MasterSystemEmulator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL2>
        $<TARGET_FILE_DIR:MasterSystemEmulator>
)