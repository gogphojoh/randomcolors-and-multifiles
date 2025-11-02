// Librerías necesarias para usar SDL y otras funciones básicas
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "SDL3_image/SDL_image.h"
#include <time.h>

// Indicamos que usaremos la parte de video de SDL (para mostrar ventanas)
#define SDL_FLAGS SDL_INIT_VIDEO

// Datos de la ventana
#define WINDOW_TITLE "Random colors and multi files"
#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 960

// Estructura que guardará la ventana y lo que dibuja en ella
struct Game {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *background;
    SDL_Event event;
    bool is_running;
    SDL_FRect src;
    SDL_FRect dst;
    int r;
};



// Declaración de funciones
bool game_init_sdl(struct Game *g);
void game_events(struct Game *g);
void game_draw(struct Game *g);
void game_free(struct Game **game);
void game_render_color(struct Game *g);
bool game_new (struct Game **game);
void game_run(struct Game *g);

// Esta función prepara SDL, crea la ventana y el entorno para dibujar
bool game_init_sdl(struct Game *g) {
    // Inicia SDL
    if (!SDL_Init(SDL_FLAGS)) {
        fprintf(stderr, "Error al iniciar SDL3: %s\n", SDL_GetError());
        return false;
    }

    // Crea la ventana
    g->window = SDL_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    if (!g->window) {
        fprintf(stderr, "Error al crear ventana: %s\n", SDL_GetError());
        return false;
    }

    // Crea el "pincel" para dibujar en la ventana
    g->renderer = SDL_CreateRenderer(g->window, NULL);
    if (!g->renderer) {
        fprintf(stderr, "Error al crear renderer: %s\n", SDL_GetError());
        return false;
    }

    /*
    SDL_Surface *icon_surf =  (IMG_Load("C_Logo.png"));
    if (!icon_surf) {
        fprintf(stderr, "Error cargando el icono de la pantalla: %s\n", SDL_GetError());
        return false;
    }
    if (!SDL_SetWindowIcon(g->window, icon_surf)) {
        fprintf(stderr, "Error al establecer el icono de la pantalla: %s\n", SDL_GetError());
        SDL_DestroySurface(icon_surf);
        return false;
    }

    SDL_DestroySurface(icon_surf);*/
    return true;
}

bool game_load_media(struct Game *g) {
    g->background = IMG_LoadTexture(g->renderer, "Simple_DirectMedia_Layer,_Logo.svg");
    g->src= (SDL_FRect){0,0,738, 405};
    g->dst= (SDL_FRect) {250,250,731,405};
    if (!g->background) {
        fprintf(stderr, "Error al crear el fondo del juego: %s\n", SDL_GetError());
        return false;
    }
    return true;
}

bool game_new (struct Game **game) {
    *game = calloc(1, sizeof(struct Game));
    if (*game == NULL) {
        fprintf(stderr, "Error al realizar Calloc para crear el juego.\n");
        return false;
    }

    struct Game *g = *game;

    if (!game_init_sdl(g)) {
        return false;
    }
    if (!game_load_media(g)) {
        return false;
    }
    g->is_running = true;
    srand((unsigned)time(NULL));

    return true;
}

// Esta función cierra todo lo que se abrió
void game_free(struct Game **game) {
    if (*game) {
        struct Game *g = *game;
        if (g->background) {
            SDL_DestroyTexture(g->background);
            g->background = NULL;
        }
        if (g->renderer) {
            SDL_DestroyRenderer(g->renderer);
            g->renderer = NULL;
        }

        if (g->window) {
            SDL_DestroyWindow(g->window);
            g->window = NULL;
        }

        SDL_Quit(); // Cierra SDL
        free(g);
        g = NULL;
        *game = NULL;
        printf("All clean!");
    }
}

void game_render_color (struct Game *g) {
    SDL_SetRenderDrawColor(g->renderer, (Uint8)rand() % 256, (Uint8)rand() % 256,(Uint8)rand() % 256,255);
}

void game_events(struct Game *g) {
    g->r = rand() % 10;
    while (SDL_PollEvent(&g->event)) {
        switch (g->event.type) {
            case SDL_EVENT_QUIT:
                g->is_running = false;
                break;
            case SDL_EVENT_KEY_DOWN:
                switch (g->event.key.scancode) {
                    case SDL_SCANCODE_ESCAPE:
                        g->is_running = false;
                        break;
                case SDL_SCANCODE_SPACE:
                        game_render_color(g);
                        break;
                case SDL_SCANCODE_BACKSPACE:
                        if (g->r == 4) {
                            SDL_DestroyTexture(g->background);
                            g->background = IMG_LoadTexture(g->renderer,"chancho.png");
                            g->src = (SDL_FRect) {0,0,2851,2390};
                            g->dst = (SDL_FRect) {250,150,713,598 };
                        }
                        else {
                            SDL_DestroyTexture(g->background);
                            g->background = IMG_LoadTexture(g->renderer,"C_Logo.png");
                            g->src = (SDL_FRect) {0,0,360,405};
                            g->dst = (SDL_FRect) {450,250,360,405 };
                        }
                        break;
                case SDL_SCANCODE_RETURN:
                        if (g->r == 4) {
                            SDL_DestroyTexture(g->background);
                            g->background = IMG_LoadTexture(g->renderer,"chancho.png");
                            g->src = (SDL_FRect) {0,0,2851,2390};
                            g->dst = (SDL_FRect) {250,150,713,598 };
                        }else {
                            SDL_DestroyTexture(g->background);
                            g->background = IMG_LoadTexture(g->renderer,"Simple_DirectMedia_Layer,_Logo.svg");
                            g->src= (SDL_FRect){0,0,738, 405};
                            g->dst= (SDL_FRect) {250,250,731,405};
                        }
                        break;
                default:
                        SDL_DestroyTexture(g->background);
                        break;
                }

                break;
            default:
                break;
        }
    }
}

void game_draw(struct Game *g) {

    //SDL_SetRenderDrawColor(g->renderer, 74, 18, 59, 255);
    SDL_RenderClear(g->renderer);
    // Color de la pantalla (Rojo, Verde, Azul, Opacidad)
    SDL_RenderTexture(g->renderer,g->background,&g->src,&g->dst);
    // Limpia la pantalla con ese color
    // Muestra el resultado en pantalla
    SDL_RenderPresent(g->renderer);
}

// Aquí se dibuja la pantalla
void game_run(struct Game *g) {
    while (g->is_running){
        game_events(g);
        game_draw(g);
        // Pausa de 0.016 segundos para dejar ver la ventana
        SDL_Delay(16);

    }
}

// Función principal: arranca, ejecuta y cierra el programa
int main(void) {

    bool exit_status = EXIT_FAILURE;
    struct Game *game = NULL;



    if (game_new(&game)) {
        game_run(game);
        exit_status = EXIT_SUCCESS;
    }
    printf("main game: %p\n", game);
    game_free(&game);
    return exit_status;
}