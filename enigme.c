#include "enigme.h"

void initEnigme(Enigme *e, char *nomFichier, SDL_Renderer *renderer) {
    // 1. Background
    SDL_Surface *surfBack = IMG_Load("back.png");
    e->background = SDL_CreateTextureFromSurface(renderer, surfBack);
    SDL_FreeSurface(surfBack);

    // 2. Lecture des Questions (nafs el logic)
    FILE *f = fopen(nomFichier, "r");
    char ligne[1024];
    int ligne_aleatoire = rand() % 14; 
    if (f != NULL) {
        for (int i = 0; i <= ligne_aleatoire; i++) fgets(ligne, sizeof(ligne), f);
        fclose(f);
        char *token = strtok(ligne, ";");
        if(token) strcpy(e->question_text, token);
        for(int j=0; j<3; j++) {
            token = strtok(NULL, ";");
            if(token) strcpy(e->choix[j], token);
        }
        token = strtok(NULL, ";");
        if(token) e->reponse_correcte = atoi(token);
    }

    // 3. Sablier & Audio
    for(int k=0; k<4; k++) {
        char name[20]; sprintf(name, "s%d.png", k+1);
        SDL_Surface *surfS = IMG_Load(name);
        e->anim_timer[k] = SDL_CreateTextureFromSurface(renderer, surfS);
        SDL_FreeSurface(surfS);
    }
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 4096);
    e->son_success = Mix_LoadWAV("win.wav");
    e->son_fail = Mix_LoadWAV("zombie.wav");
    e->musique_tictac = Mix_LoadMUS("tictac.mp3");

    e->resolu = 0;
    e->frame_timer = 0;
    e->start_tick = SDL_GetTicks();
    e->pos_timer = (SDL_Rect){700, 30, 60, 90};
    Mix_PlayMusic(e->musique_tictac, -1);
}

void animateEnigme(Enigme *e) {
    Uint32 elapsed = SDL_GetTicks() - e->start_tick;
    if (elapsed < 5000) e->frame_timer = 0;
    else if (elapsed < 10000) e->frame_timer = 1;
    else if (elapsed < 15000) e->frame_timer = 2;
    else if (elapsed < 20000) e->frame_timer = 3;
    else if (e->resolu == 0) {
        e->resolu = -1;
        Mix_HaltMusic();
        Mix_PlayChannel(-1, e->son_fail, 0);
    }
}

// --- AHAMM MODIFICATION HNE ---
int verifierEnigme(Enigme *e, SDL_Event event) {
    if (event.type == SDL_MOUSEBUTTONDOWN) { // Detection mta el clic
        int x = event.button.x;
        int y = event.button.y;
        int r = -1;

        // Thabbet ken el clic jé fou9 wa7da mel les zones mta el choices
        // Zone x: mel 80 lel 500 px (3ordh el klam)
        // Zone y: t-tabadel kol choice (250, 310, 370)
        for (int i = 0; i < 3; i++) {
            int y_start = 250 + (i * 60);
            int y_end = y_start + 40; // el choice fih 40px hauteur

            if (x >= 80 && x <= 500 && y >= y_start && y <= y_end) {
                r = i + 1; // 1 walla 2 walla 3
            }
        }

        if (r != -1) {
            Mix_HaltMusic();
            if (r == e->reponse_correcte) {
                Mix_PlayChannel(-1, e->son_success, 0);
                e->resolu = 1;
                return 1;
            } else {
                Mix_PlayChannel(-1, e->son_fail, 0);
                e->resolu = -1;
                return 0;
            }
        }
    }
    return -1;
}

void afficherEnigme(Enigme e, SDL_Renderer *renderer, TTF_Font *font) {
    SDL_RenderCopy(renderer, e.background, NULL, NULL);
    SDL_Color white = {255, 255, 255};
    
    // Affichage Question
    SDL_Surface *sQ = TTF_RenderText_Blended(font, e.question_text, white);
    SDL_Texture *tQ = SDL_CreateTextureFromSurface(renderer, sQ);
    SDL_Rect rQ = {50, 100, sQ->w, sQ->h};
    SDL_RenderCopy(renderer, tQ, NULL, &rQ);
    SDL_FreeSurface(sQ); SDL_DestroyTexture(tQ);

    // Affichage Choices
    for(int i=0; i<3; i++) {
        char buf[150];
        sprintf(buf, "> %s", e.choix[i]); // Na7ina el arkam bch n-kounou modern
        SDL_Surface *sC = TTF_RenderText_Blended(font, buf, white);
        SDL_Texture *tC = SDL_CreateTextureFromSurface(renderer, sC);
        SDL_Rect rC = {80, 250 + (i*60), sC->w, sC->h};
        SDL_RenderCopy(renderer, tC, NULL, &rC);
        SDL_FreeSurface(sC); SDL_DestroyTexture(tC);
    }
    
    SDL_RenderCopy(renderer, e.anim_timer[e.frame_timer], NULL, &e.pos_timer);
}

void libererEnigme(Enigme *e) {
    if(e->background) SDL_DestroyTexture(e->background);
    for(int i=0; i<4; i++) SDL_DestroyTexture(e->anim_timer[i]);
    Mix_FreeChunk(e->son_success);
    Mix_FreeChunk(e->son_fail);
    Mix_FreeMusic(e->musique_tictac);
}
