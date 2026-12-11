#include "SDL.h"

int main(int argc, char* argv[]) {
    int speed = 4;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Run",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        480,
        680,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Point shape[4] = {{500, 500}, {500, 1000}, {1000, 500}, {500, 500}};
    SDL_Point shape2[4] = {{1000, 1000}, {1000, 500}, {500, 1000}, {1000, 1000}};

    SDL_Rect rect;
    rect.x = 500;
    rect.y = 500;
    rect.w = 500;
    rect.h = 500;

    bool run = true;
    SDL_Event e;

    while (run) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_FINGERDOWN) {
                rect.x = 500;
            }
            if (e.type == SDL_QUIT) {
                run = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &rect);
        rect.x -= speed / 3;

        SDL_RenderDrawLines(renderer, shape, 4);
        SDL_RenderDrawLines(renderer, shape2, 4);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
