cmake_minimum_required(VERSION 3.27.8)
project(MasterSystemEmulator C)

set(CMAKE_C_STANDARD 11)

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
        src/vdp/vram.c)
