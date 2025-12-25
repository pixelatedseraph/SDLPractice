#include<stdio.h>
#include<stdlib.h>
#include<SDL2/SDL.h>
#include<stdbool.h>

/* return false when function is error free */

#define MALLOC_EXCEPTION     0
#define SDL_INIT_EXCEPTION   1
#define SDL_WINDOW_EXCEPTION 2
#define SDL_RENDER_EXCEPTION 3

typedef struct Game{
    SDL_Window* window;
    SDL_Renderer* render;
}Game;

static Game* create_game(){
    Game* g = malloc(sizeof(Game));
    if(!g){
        fprintf(stderr,"Malloc failed\n");
        exit(MALLOC_EXCEPTION);
    }
    g->window = NULL;
    g->render = NULL;
    return g;
}

void sdl_cleanup(Game* gObject){
    SDL_DestroyRenderer(gObject->render);
    SDL_DestroyWindow(gObject->window);
    SDL_Quit();
    free(gObject);
}

Game* sdl_init (){
    if(SDL_Init(SDL_INIT_EVERYTHING)) {
        fprintf(stderr,"Error initalzing SDL %s\n",SDL_GetError());
        exit(SDL_INIT_EXCEPTION);
    }
    Game* gObject = create_game();
    gObject->window = SDL_CreateWindow("Game Window",
                                        SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED,
                                        600,480,0);
    if(!gObject->window){
        fprintf(stderr,"Error Creating a Window %s\n",SDL_GetError());
        SDL_Quit();
        free(gObject);
        exit(SDL_WINDOW_EXCEPTION);
    }
    gObject->render = SDL_CreateRenderer(gObject->window , -1 , 0);
    if(!gObject->render){
        fprintf(stderr,"Error Creating a Renderer %s\n",SDL_GetError());
        SDL_DestroyWindow(gObject->window);
        SDL_Quit();
        free(gObject->window);
        free(gObject);
        exit(SDL_RENDER_EXCEPTION); 
    }
    return gObject;
}
int main(){
    Game* gObject = sdl_init();
    sdl_cleanup(gObject);
    printf("all good\n");
    return 0;
}