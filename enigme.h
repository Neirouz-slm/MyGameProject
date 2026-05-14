#ifndef ENIGME_H
#define ENIGME_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    SDL_Texture *background;
    char question_text[256];
    char choix[3][128];
    int reponse_correcte;
    int resolu;

    SDL_Texture *anim_timer[4]; 
    SDL_Rect pos_timer;
    int frame_timer;
    Uint32 start_tick;

    Mix_Chunk *son_success;
    Mix_Chunk *son_fail;
    Mix_Music *musique_tictac;
} Enigme;

void initEnigme(Enigme *e, char *nomFichier, SDL_Renderer *renderer);
void afficherEnigme(Enigme e, SDL_Renderer *renderer, TTF_Font *font);
void animateEnigme(Enigme *e);
int verifierEnigme(Enigme *e, SDL_Event event);
void libererEnigme(Enigme *e);

#endif
