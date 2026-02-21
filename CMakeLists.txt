cmake_minimum_required(VERSION 3.11)
project(Project C)  # Project in C

set(CMAKE_C_STANDARD 17)

# --- Add your executable ---
add_executable(Project
        main.c
        ui.c
        sun.c
        plants.c
        zombie.c
        lawnmower.c
        shop.c
        coins.c
        music.c
        )

# --- Include Raylib headers ---
include_directories("C:/raylib/include")

# --- Link Raylib library by full path + Windows system libs ---
target_link_libraries(Project
        "C:/raylib/lib/libraylib.a"  # full path to your MinGW-built Raylib
        opengl32 gdi32 winmm
        )

# --- Optional: Web platform settings (if ever needed) ---
if (PLATFORM STREQUAL "Web")
    set_target_properties(Project PROPERTIES SUFFIX ".html")
    target_link_options(Project INTERFACE
            "SHELL:-s USE_GLFW=3"
            "SHELL:-s ASSERTIONS=1"
            "SHELL:-s WASM=1"
            "SHELL:-s ASYNCIFY"
            "SHELL:-s GL_ENABLE_GET_PROC_ADDRESS=1"
            )
endif()

# --- Optional: macOS support (if you ever move the project) ---
if (APPLE)
    find_library(IOKIT IOKit)
    find_library(COCOA Cocoa)
    find_library(OPENGL OpenGL)
    target_link_libraries(Project ${IOKIT} ${COCOA} ${OPENGL})
endif()
