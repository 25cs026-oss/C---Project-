/* Specify minimum CMake version required for this build system (version 3.10 or later) */
cmake_minimum_required(VERSION 3.10)
/* Define the project name as "ChessBoard" */
project(ChessBoard)

/* Set the C language standard to C99 for the entire project */
set(CMAKE_C_STANDARD 99)

/* Find and locate the SDL2 package using CONFIG mode for configuration files */
/* This makes SDL2 library targets available for linking (SDL2::SDL2 and SDL2::SDL2main) */
find_package(SDL2 REQUIRED CONFIG)

/* Create an executable target named "app" from the source file src/main.c */
add_executable(app src/main.c)

/* Link the SDL2 libraries to the app executable */
/* SDL2::SDL2 provides the main SDL2 library functionality */
/* SDL2::SDL2main provides the main entry point for SDL2 on certain platforms */
target_link_libraries(app PRIVATE SDL2::SDL2 SDL2::SDL2main)

/* Add include directories for header file search paths */
/* This allows the compiler to find SDL2 headers and custom project headers */
target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
