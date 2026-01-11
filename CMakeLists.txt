cmake_minimum_required(VERSION 3.27.8)
project(MasterSystemEmulator C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake_modules)

set(SDL2_PATH ${CMAKE_SOURCE_DIR}/libraries/SDL)
set(SDL2_LIBRARY ${SDL2_PATH}/bin/SDL2.dll)
set(SDL2_INCLUDE_DIR ${SDL2_PATH}/include)
find_package(SDL2 REQUIRED)

include_directories(${SDL2_INCLUDE_DIR})
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/libraries/SDL/include)

add_executable(MasterSystemEmulator src/main.c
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
        include/gui/debug/trace.h)


if(WIN32)
    target_link_options(MasterSystemEmulator PRIVATE -mconsole)
endif()

target_link_libraries(${PROJECT_NAME} ${SDL2_LIBRARY})

add_custom_command(TARGET MasterSystemEmulator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/libraries/SDL/bin/SDL2.dll"
        $<TARGET_FILE_DIR:MasterSystemEmulator>)
