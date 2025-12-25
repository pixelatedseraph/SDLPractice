#include <stdio.h>
#include <SDL2/SDL.h>

int main(void) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }


    SDL_Window *win = SDL_CreateWindow(
        "image viewer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        600,
        480,
        SDL_WINDOW_SHOWN
    );

    if (!win) {
        printf("Window error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *ren = SDL_CreateRenderer(
        win, -1, SDL_RENDERER_ACCELERATED
    );

    if (!ren) {
        printf("Renderer error: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    //  THIS is what actually makes the window appear
    SDL_SetRenderDrawColor(ren, 0, 255, 255, 255);
    SDL_RenderClear(ren);
    SDL_RenderPresent(ren);

    SDL_Event e;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = 0;
        }
        SDL_Delay(16);
    }

    SDL_Surface* surface = SDL_GetWindowSurface(win);
    SDL_FillRect(surface,NULL,0xFFFFFFF);
    SDL_UpdateWindowSurface(win);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
