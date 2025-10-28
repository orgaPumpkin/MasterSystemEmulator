cmake_minimum_required(VERSION 3.27.8)
project(MasterSystemEmulator C)

set(CMAKE_C_STANDARD 11)

add_executable(MasterSystemEmulator src/main.c
        include/ports/ports.h
        src/ports/ports.c
        include/vdp/vdp_commands.h)
