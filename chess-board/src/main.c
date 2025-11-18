/* Include SDL2 library header for graphics, events, and window management */
#include <SDL2/SDL.h>
/* Include standard I/O library for printf and console output */
#include <stdio.h>

/* Function: main - Entry point of the SDL2 test application
   Parameters: int argc - Argument count, char *argv[] - Argument values
   Purpose: Create a simple SDL2 window and display it for 2 seconds */
int main(int argc, char *argv[]) {
    /* Initialize SDL library with VIDEO module for window and rendering support */
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        /* If initialization fails, print error message from SDL */
        printf("SDL init error: %s\n", SDL_GetError());
        /* Return 1 to indicate an error occurred */
        return 1;
    }

    /* Create a window with title "SDL2 test" centered on screen with 640x480 dimensions */
    SDL_Window *win = SDL_CreateWindow(
        "SDL2 test",
        /* Position window at center of screen horizontally */
        SDL_WINDOWPOS_CENTERED,
        /* Position window at center of screen vertically */
        SDL_WINDOWPOS_CENTERED,
        /* Window width in pixels */
        640,
        /* Window height in pixels */
        480,
        /* Window flags: SDL_WINDOW_SHOWN means window is visible */
        SDL_WINDOW_SHOWN
    );

    /* Check if window creation was successful */
    if (!win) {
        /* If window creation failed, print error message */
        printf("Window error: %s\n", SDL_GetError());
        /* Shut down SDL library */
        SDL_Quit();
        /* Return 1 to indicate an error occurred */
        return 1;
    }

    /* Pause execution for 2000 milliseconds (2 seconds) to keep window visible */
    SDL_Delay(2000);
    /* Destroy the window and free associated resources */
    SDL_DestroyWindow(win);
    /* Shut down SDL library and release all resources */
    SDL_Quit();
    /* Return 0 to indicate successful program termination */
    return 0;
}

