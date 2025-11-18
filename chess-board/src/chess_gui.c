/* Include SDL2 library header for graphics, events, and window management */
#include <SDL2/SDL.h>
/* Include standard I/O library for printf and error reporting */
#include <stdio.h>

/* Define the board grid size as 8x8 (standard chess board) */
#define BOARD_SIZE 8
/* Define each square's pixel size as 80x80 pixels */
#define SQUARE_SIZE 80
/* Calculate total window width: 8 squares * 80 pixels = 640 pixels */
#define WINDOW_WIDTH  (BOARD_SIZE * SQUARE_SIZE)
/* Calculate total window height: 8 squares * 80 pixels = 640 pixels */
#define WINDOW_HEIGHT (BOARD_SIZE * SQUARE_SIZE)

/* Define an enumeration for piece types on the board */
typedef enum {
    /* EMPTY represents a square with no piece (value 0) */
    EMPTY = 0,
    /* PAWN represents a pawn piece (value 1) */
    PAWN  = 1
} Piece;

/* Define a structure to hold the entire chess board state */
typedef struct {
    /* 2D array of Piece enums representing the 8x8 board grid */
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

/* Function: init_board - Initialize all squares on the board to EMPTY
   Parameters: ChessBoard *b - Pointer to the board structure
   Purpose: Clear the board by setting all squares to EMPTY state */
void init_board(ChessBoard *b) {
    /* Loop through all rows (0 to 7) */
    for (int r = 0; r < BOARD_SIZE; ++r)
        /* Loop through all columns (0 to 7) */
        for (int c = 0; c < BOARD_SIZE; ++c)
            /* Set each square to EMPTY (no piece) */
            b->board[r][c] = EMPTY;
}

/* Function: draw_square - Render a single chess board square
   Parameters: SDL_Renderer *ren - Rendering context, int row - Row index, int col - Column index
   Purpose: Draw one square in the appropriate color (light or dark) based on checkerboard pattern */
void draw_square(SDL_Renderer *ren, int row, int col) {
    /* Calculate the pixel x-coordinate for this column */
    int x = col * SQUARE_SIZE;
    /* Calculate the pixel y-coordinate for this row */
    int y = row * SQUARE_SIZE;

    /* Determine if this square should be light or dark using checkerboard pattern
       Light squares occur when (row + col) is even */
    int light = ((row + col) % 2 == 0);
    /* If this is a light square, set color to light brown (RGB: 240, 217, 181) */
    if (light)
        SDL_SetRenderDrawColor(ren, 240, 217, 181, 255); /* light brown */
    /* Otherwise, set color to dark brown (RGB: 181, 136, 99) */
    else
        SDL_SetRenderDrawColor(ren, 181, 136, 99, 255);  /* dark brown */

    /* Create a rectangle structure representing the square's dimensions and position */
    SDL_Rect rect = { x, y, SQUARE_SIZE, SQUARE_SIZE };
    /* Fill the rectangle with the previously set color */
    SDL_RenderFillRect(ren, &rect);
}

/* Function: draw_board - Render the entire chess board
   Parameters: SDL_Renderer *ren - Rendering context
   Purpose: Draw all 64 squares of the chess board with appropriate colors */
void draw_board(SDL_Renderer *ren) {
    /* Iterate through all rows (0 to 7) */
    for (int r = 0; r < BOARD_SIZE; ++r)
        /* Iterate through all columns (0 to 7) */
        for (int c = 0; c < BOARD_SIZE; ++c)
            /* Draw each individual square */
            draw_square(ren, r, c);
}

/* Function: draw_pawn - Render a pawn piece as a filled circle
   Parameters: SDL_Renderer *ren - Rendering context, int cx - Center X, int cy - Center Y, int radius - Circle radius
   Purpose: Draw a circular pawn piece at the specified center coordinates */
void draw_pawn(SDL_Renderer *ren, int cx, int cy, int radius) {
    /* Set rendering color to black (RGB: 20, 20, 20) for the pawn piece */
    SDL_SetRenderDrawColor(ren, 20, 20, 20, 255); /* black pawn */

    /* Nested loop to draw a filled circle using Bresenham-like algorithm */
    /* Outer loop: iterate through all y-offsets from -radius to +radius */
    for (int dy = -radius; dy <= radius; ++dy) {
        /* Inner loop: iterate through all x-offsets from -radius to +radius */
        for (int dx = -radius; dx <= radius; ++dx) {
            /* Check if the point (dx, dy) is within the circle using distance formula
               If dx² + dy² ≤ radius², the point is inside the circle */
            if (dx*dx + dy*dy <= radius*radius) {
                /* Draw a point at the calculated screen position */
                SDL_RenderDrawPoint(ren, cx + dx, cy + dy);
            }
        }
    }
}

/* Function: draw_pieces - Render all pawn pieces on the board
   Parameters: SDL_Renderer *ren - Rendering context, const ChessBoard *b - Pointer to board
   Purpose: Iterate through all squares and draw pawns where they exist */
void draw_pieces(SDL_Renderer *ren, const ChessBoard *b) {
    /* Outer loop: iterate through all rows (0 to 7) */
    for (int r = 0; r < BOARD_SIZE; ++r) {
        /* Inner loop: iterate through all columns (0 to 7) */
        for (int c = 0; c < BOARD_SIZE; ++c) {
            /* Check if the current square contains a pawn */
            if (b->board[r][c] == PAWN) {
                /* Calculate the center X coordinate of this square */
                int cx = c * SQUARE_SIZE + SQUARE_SIZE / 2;
                /* Calculate the center Y coordinate of this square */
                int cy = r * SQUARE_SIZE + SQUARE_SIZE / 2;
                /* Set the radius to one-third of the square size for proper proportions */
                int radius = SQUARE_SIZE / 3;
                /* Draw the pawn circle at the calculated center position */
                draw_pawn(ren, cx, cy, radius);
            }
        }
    }
}

/* Function: toggle_piece - Add or remove a pawn at the specified board position
   Parameters: ChessBoard *b - Pointer to board, int row - Row index, int col - Column index
   Purpose: Toggle between EMPTY and PAWN states at the clicked square */
void toggle_piece(ChessBoard *b, int row, int col) {
    /* Check if the given position is outside the valid board boundaries (0-7 for both) */
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE)
        /* Exit the function without making changes for out-of-bounds coordinates */
        return;

    /* Check if the target square is currently empty */
    if (b->board[row][col] == EMPTY)
        /* If empty, place a pawn on the square */
        b->board[row][col] = PAWN;
    else
        /* If occupied (has a pawn), remove it by setting to EMPTY */
        b->board[row][col] = EMPTY;
}

/* Function: main - Entry point of the chess GUI application
   Parameters: int argc - Argument count, char *argv[] - Argument values
   Purpose: Initialize SDL, create window, handle events, and run the main game loop */
int main(int argc, char *argv[]) {
    /* Suppress unused parameter warnings by casting argc and argv to void */
    (void)argc; (void)argv;

    /* Initialize SDL library with VIDEO module (window and rendering support) */
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        /* If initialization fails, print error message and exit with code 1 */
        printf("SDL_Init error: %s\n", SDL_GetError());
        return 1;
    }

    /* Create the main application window with specified title, position, and size */
    SDL_Window *win = SDL_CreateWindow(
        "Chess Board - Click to place/remove pieces",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    /* Check if window creation was successful */
    if (!win) {
        /* If window creation failed, print error and exit */
        printf("SDL_CreateWindow error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    /* Create a renderer for the window with hardware acceleration and vsync enabled */
    SDL_Renderer *ren = SDL_CreateRenderer(
        win, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    /* Check if renderer creation was successful */
    if (!ren) {
        /* If renderer creation failed, clean up window and exit */
        printf("SDL_CreateRenderer error: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    /* Declare a ChessBoard structure to store the board state */
    ChessBoard board;
    /* Initialize the board by setting all squares to EMPTY */
    init_board(&board);

    /* Flag to control the main game loop (1 = continue, 0 = exit) */
    int running = 1;
    /* Event structure to receive user input (mouse clicks, key presses, etc.) */
    SDL_Event ev;

    /* Main game loop: continues while running flag is 1 */
    while (running) {
        /* Event handling: process all pending events in the queue */
        while (SDL_PollEvent(&ev)) {
            /* Switch based on the type of event received */
            switch (ev.type) {
            /* Handle window close event (user clicked X button) */
            case SDL_QUIT:
                /* Set running to 0 to exit the main loop */
                running = 0;
                break;

            /* Handle mouse button press event */
            case SDL_MOUSEBUTTONDOWN:
                /* Check if the left mouse button was pressed */
                if (ev.button.button == SDL_BUTTON_LEFT) {
                    /* Get the mouse X coordinate at time of click */
                    int mouse_x = ev.button.x;
                    /* Get the mouse Y coordinate at time of click */
                    int mouse_y = ev.button.y;

                    /* Convert pixel X coordinate to board column (0-7) */
                    int col = mouse_x / SQUARE_SIZE;
                    /* Convert pixel Y coordinate to board row (0-7) */
                    int row = mouse_y / SQUARE_SIZE;

                    /* Toggle the piece state at the clicked board position */
                    toggle_piece(&board, row, col);
                }
                break;

            /* Handle keyboard key press event */
            case SDL_KEYDOWN:
                /* Check if the pressed key is the ESCAPE key */
                if (ev.key.keysym.sym == SDLK_ESCAPE)
                    /* Exit the application when ESCAPE is pressed */
                    running = 0;
                break;
            }
        }

        /* Set the render clear color to white (RGB: 255, 255, 255) */
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        /* Clear the entire screen with the white color */
        SDL_RenderClear(ren);

        /* Render the chess board with checkerboard pattern */
        draw_board(ren);
        /* Render all pawn pieces currently on the board */
        draw_pieces(ren, &board);

        /* Present the rendered frame to the display window */
        SDL_RenderPresent(ren);
    }

    /* Clean up: destroy the renderer to free allocated resources */
    SDL_DestroyRenderer(ren);
    /* Clean up: destroy the window to free allocated resources */
    SDL_DestroyWindow(win);
    /* Clean up: shut down SDL library and release all resources */
    SDL_Quit();
    /* Return 0 to indicate successful program termination */
    return 0;
}
