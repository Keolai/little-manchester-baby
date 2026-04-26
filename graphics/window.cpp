#include <SDL3/SDL.h>
#include "window.h"

#define WINDOW_HEIGHT 320
#define WINDOW_WIDTH 320
#define BABY_MEMORY_SIZE 32

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
bool app_done = false;

float rectangle_width = WINDOW_WIDTH / (sizeof(int) * 8); // we want 32
float rectangle_height = WINDOW_HEIGHT / BABY_MEMORY_SIZE;

int init_window()
{

    SDL_Init(SDL_INIT_VIDEO); // Initialize SDL3

    // SDL_SetAppMetadata("Example Renderer Clear", "1.0", "com.example.renderer-clear");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return -1;
    }

    if (!SDL_CreateWindowAndRenderer("baby memory", WINDOW_WIDTH * 2, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return -1;
    }
    SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH * 2, WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    return 0;
}

int loop()
{
    while (!app_done)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                app_done = true;
                quit_window();
            }
        }
    }
    return 0;
}

int draw_memory(int memset[][32])
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    SDL_FRect rects[BABY_MEMORY_SIZE * 32];

    for (int k = 0; k < 2; k++) //show both memory states side by side
    {
        int *mem = memset[k];
        for (int i = 0; i < BABY_MEMORY_SIZE; i++)
        {
            int current_row = mem[i];
            float rect_top_offset = rectangle_height * i;
            for (int j = 0; j < 32; j++)
            {
                int rect_index = (i * BABY_MEMORY_SIZE) + j;
                char cur_byte = current_row >> (32 - j) & 0b1; // mask out the least significant bit
                if (cur_byte)
                {
                    rects[rect_index] = {rectangle_width * j + (WINDOW_WIDTH * k), rect_top_offset, rectangle_width, rectangle_height};
                }
                else
                {
                    rects[rect_index] = {0, 0, 0, 0}; // maybe?
                }
            }
        }
        SDL_SetRenderDrawColor(renderer, k * 255, 255, 255, SDL_ALPHA_OPAQUE); /* white, full alpha */
        SDL_RenderFillRects(renderer, rects, SDL_arraysize(rects));
    }

    SDL_RenderPresent(renderer);
    return 0;
}

int quit_window()
{
    SDL_DestroyWindow(window);
    SDL_Quit();
    printf("SDL quitting...\n");
    return 0;
}
