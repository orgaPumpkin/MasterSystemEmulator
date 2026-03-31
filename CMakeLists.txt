cmake_minimum_required(VERSION 3.27.8)
project(MasterSystemEmulator C CXX)
set(CMAKE_C_STANDARD 11)
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
# Paths
set(CIMGUI_DIR ${CMAKE_SOURCE_DIR}/libraries/cimgui)
set(CIMGUI_IMGUI_DIR ${CIMGUI_DIR}/imgui)
set(CIMGUI_BACKENDS ${CIMGUI_IMGUI_DIR}/backends)
set(GL3W_DIR ${CIMGUI_IMGUI_DIR}/examples/libs/gl3w)
set(SFD_PATH ${CMAKE_SOURCE_DIR}/libraries/sfd)
set(CJSON_PATH ${CMAKE_SOURCE_DIR}/libraries/cJSON)

# simple file dialog (sfd) sources
set(SFD_SOURCES
        ${SFD_PATH}/src/sfd.c
)
set(SFD_HEADERS
        ${SFD_PATH}/src/sfd.h
)

set(CJSON_SOURCES
        ${CJSON_PATH}/cJSON.c
)
set(CJSON_HEADERS
        ${CJSON_PATH}/cJSON.h
)

# ImGui / cimgui sources
set(IMGUI_SOURCES
        ${CIMGUI_DIR}/cimgui.cpp
        ${CIMGUI_IMGUI_DIR}/imgui.cpp
        ${CIMGUI_IMGUI_DIR}/imgui_draw.cpp
        ${CIMGUI_IMGUI_DIR}/imgui_demo.cpp
        ${CIMGUI_IMGUI_DIR}/imgui_widgets.cpp
        ${CIMGUI_IMGUI_DIR}/imgui_tables.cpp
        ${CIMGUI_BACKENDS}/imgui_impl_opengl3.cpp
        ${CIMGUI_BACKENDS}/imgui_impl_sdl2.cpp
)

# ImGui compile definitions
set(IMGUI_DEFINES
        "IMGUI_DISABLE_OBSOLETE_FUNCTIONS=1"
        "CIMGUI_USE_OPENGL3"
        "CIMGUI_USE_SDL2"
)

# Optionally enable freetype
option(IMGUI_FREETYPE "add Freetype2" OFF)
if(IMGUI_FREETYPE)
    find_package(Freetype REQUIRED)
    list(APPEND IMGUI_SOURCES ${CIMGUI_IMGUI_DIR}/misc/freetype/imgui_freetype.cpp)
    list(APPEND IMGUI_DEFINES "CIMGUI_FREETYPE=1")
    list(APPEND IMGUI_LIBRARIES freetype)
endif()

# OpenGL lib selection
if(WIN32)
    list(APPEND IMGUI_LIBRARIES opengl32)
else()
    list(APPEND IMGUI_LIBRARIES GL)
endif()

# FetchContent: SDL2
include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)

FetchContent_Declare(
        SDL2
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-2.30.12
)
FetchContent_MakeAvailable(SDL2)
# SDL2 target provided by the project is typically `SDL2` or `SDL2::SDL2`. Prefer `SDL2` here.
# make SDL include directory available to targets via target_link_libraries


# Build cimgui_sdl as a shared lib
add_library(cimgui_sdl SHARED ${IMGUI_SOURCES})
target_include_directories(cimgui_sdl PUBLIC
        ${CIMGUI_DIR}
        ${CIMGUI_IMGUI_DIR}
        ${GL3W_DIR}
)
target_compile_definitions(cimgui_sdl PUBLIC ${IMGUI_DEFINES})
target_link_libraries(cimgui_sdl PUBLIC ${IMGUI_LIBRARIES} SDL2)

if(WIN32)
    target_compile_definitions(cimgui_sdl PUBLIC "IMGUI_IMPL_API=extern \"C\" __declspec(dllexport)")
else()
    target_compile_definitions(cimgui_sdl PUBLIC "IMGUI_IMPL_API=extern \"C\"")
endif()

# Build simple file dialog as static lib
add_library(sfd STATIC ${SFD_SOURCES} ${SFD_HEADERS})
target_include_directories(sfd PUBLIC ${SFD_PATH}/src)

add_library(cjson STATIC ${CJSON_SOURCES} ${CJSON_HEADERS})
target_include_directories(cjson PUBLIC ${CJSON_PATH})

# Project sources and headers
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/libraries)
file(GLOB_RECURSE HEADER_FILES
        ${CMAKE_SOURCE_DIR}/include/*.h
)
file(GLOB_RECURSE SOURCE_FILES
        ${CMAKE_SOURCE_DIR}/src/*.c
)

add_executable(MasterSystemEmulator ${SOURCE_FILES} ${HEADER_FILES})
target_compile_definitions(MasterSystemEmulator PUBLIC -DCIMGUI_USE_OPENGL3 -DCIMGUI_USE_SDL2)

# Link required libraries
target_link_libraries(MasterSystemEmulator PRIVATE SDL2 cimgui_sdl sfd cjson)

# Mingw console option
if(MINGW)
    target_link_options(MasterSystemEmulator PRIVATE "-mconsole")
endif()

# Copy SDL2 runtime next to the executable after build (if SDL2 target exists)
add_custom_command(TARGET MasterSystemEmulator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL2>
        $<TARGET_FILE_DIR:MasterSystemEmulator>
)