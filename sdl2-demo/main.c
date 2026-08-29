#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define NES_WIDTH 256
#define NES_HEIGHT 240
#define SCALE 3

static uint32_t framebuffer[NES_WIDTH * NES_HEIGHT];

static void draw_test_pattern(int frame)
{
    for (int y = 0; y < NES_HEIGHT; y++) {
        for (int x = 0; x < NES_WIDTH; x++) {
            uint8_t r = (uint8_t)((x + frame) & 0xFF);
            uint8_t g = (uint8_t)((y + frame) & 0xFF);
            uint8_t b = (uint8_t)((x + y) & 0xFF);

            framebuffer[y * NES_WIDTH + x] =
                0xFF000000u |
                ((uint32_t)r << 16) |
                ((uint32_t)g << 8) |
                b;
        }
    }
}

int main(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "NES SDL2 Demo",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        NES_WIDTH * SCALE,
        NES_HEIGHT * SCALE,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture *texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        NES_WIDTH,
        NES_HEIGHT
    );

    if (!texture) {
        fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    int frame = 0;

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        running = false;
                        break;

                    case SDLK_z:
                        printf("NES A pressed\n");
                        break;

                    case SDLK_x:
                        printf("NES B pressed\n");
                        break;

                    case SDLK_RETURN:
                        printf("NES START pressed\n");
                        break;

                    case SDLK_RSHIFT:
                    case SDLK_LSHIFT:
                        printf("NES SELECT pressed\n");
                        break;

                    case SDLK_UP:
                        printf("NES UP pressed\n");
                        break;

                    case SDLK_DOWN:
                        printf("NES DOWN pressed\n");
                        break;

                    case SDLK_LEFT:
                        printf("NES LEFT pressed\n");
                        break;

                    case SDLK_RIGHT:
                        printf("NES RIGHT pressed\n");
                        break;
                }
            }
        }

        draw_test_pattern(frame++);

        SDL_UpdateTexture(
            texture,
            NULL,
            framebuffer,
            NES_WIDTH * sizeof(uint32_t)
        );

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}