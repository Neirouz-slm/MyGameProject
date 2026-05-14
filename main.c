#include "enigme.h"

int main(int argc, char *argv[]) {
    // 1. Initialisation
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) return -1;
    if (TTF_Init() < 0) return -1;
    if (IMG_Init(IMG_INIT_PNG) == 0) return -1;
    
    srand(time(NULL));

    SDL_Window *window = SDL_CreateWindow("Looba - Seleciton Menu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Font lel Menu wel Quiz
    TTF_Font *font = TTF_OpenFont("arial.ttf", 28);
    if (!font) { printf("Erreur Font: %s\n", TTF_GetError()); return -1; }

    SDL_Color white = {255, 255, 255}, green = {0, 255, 0}, red = {255, 0, 0};

    int etat = 0; // 0: Menu, 1: Quiz, 2: Puzzle, 3: Score Final
    int continuer = 1;
    SDL_Event event;
    
    // Data mta el Quiz
    Enigme en;
    int quiz_initialized = 0;
    int score = 0, total_ques = 0;
    char feedback[50] = "";

    // Chargement background el menu (el fergha)
    SDL_Surface *sMenu = IMG_Load("back_menu.png"); 
    SDL_Texture *tMenu = SDL_CreateTextureFromSurface(renderer, sMenu);
    SDL_FreeSurface(sMenu);

    // --- Game Loop ---
    while (continuer) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) continuer = 0;

            // --- NAVIGATION MENU ---
            if (etat == 0) {
                if (event.type == SDL_MOUSEBUTTONDOWN) {
                    int x = event.button.x;
                    int y = event.button.y;

                    // Detection Clic Quiz (Rectangle 200, 200, 400, 80)
                    if (x >= 200 && x <= 600 && y >= 200 && y <= 280) {
                        etat = 1; 
                    }
                    // Detection Clic Puzzle (Rectangle 200, 350, 400, 80)
                    else if (x >= 200 && x <= 600 && y >= 350 && y <= 430) {
                        etat = 2;
                    }
                }
            }
            // --- LOGIC QUIZ ---
            else if (etat == 1) {
                if (!quiz_initialized) {
                    initEnigme(&en, "questions.txt", renderer);
                    quiz_initialized = 1;
                }

                if (en.resolu == 0) {
                    int res = verifierEnigme(&en, event); 
                    if (res != -1) {
                        total_ques++;
                        if (res == 1) { score++; strcpy(feedback, "CORRECT !"); }
                        else { strcpy(feedback, "INCORRECT !"); }
                        
                        // Affichage feedback dharfeyan
                        SDL_RenderClear(renderer);
                        afficherEnigme(en, renderer, font);
                        SDL_Surface *sf = TTF_RenderText_Blended(font, feedback, (res == 1) ? green : red);
                        SDL_Texture *tf = SDL_CreateTextureFromSurface(renderer, sf);
                        SDL_Rect rf = {400 - sf->w/2, 480, sf->w, sf->h};
                        SDL_RenderCopy(renderer, tf, NULL, &rf);
                        SDL_RenderPresent(renderer);
                        SDL_Delay(1200);
                        SDL_FreeSurface(sf); SDL_DestroyTexture(tf);

                        if (total_ques >= 10) { etat = 3; } // Fin
                        else {
                            libererEnigme(&en);
                            initEnigme(&en, "questions.txt", renderer);
                        }
                    }
                }
            }
        }

        SDL_RenderClear(renderer);

        if (etat == 0) {
            // 1. Rassem el Background
            SDL_RenderCopy(renderer, tMenu, NULL, NULL);

            // 2. Rassem el Rectangles mta el boutons (transparents chwaya)
            SDL_Rect bQuiz = {200, 200, 400, 80};
            SDL_Rect bPuzzle = {200, 350, 400, 80};
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 50, 50, 50, 180); // Gris clair avec alpha
            SDL_RenderFillRect(renderer, &bQuiz);
            SDL_RenderFillRect(renderer, &bPuzzle);

            // 3. Rassem el Texte fou9 el boutons
            SDL_Surface *s1 = TTF_RenderText_Blended(font, "ACCEDER AU QUIZ", white);
            SDL_Texture *t1 = SDL_CreateTextureFromSurface(renderer, s1);
            SDL_Rect r1 = {400 - s1->w/2, 222, s1->w, s1->h};
            SDL_RenderCopy(renderer, t1, NULL, &r1);
            
            SDL_Surface *s2 = TTF_RenderText_Blended(font, "ACCEDER AU PUZZLE", white);
            SDL_Texture *t2 = SDL_CreateTextureFromSurface(renderer, s2);
            SDL_Rect r2 = {400 - s2->w/2, 372, s2->w, s2->h};
            SDL_RenderCopy(renderer, t2, NULL, &r2);

            SDL_FreeSurface(s1); SDL_DestroyTexture(t1);
            SDL_FreeSurface(s2); SDL_DestroyTexture(t2);
        }
        else if (etat == 1) {
            if (en.resolu == 0) animateEnigme(&en);
            else if (en.resolu == -1) { total_ques++; libererEnigme(&en); initEnigme(&en, "questions.txt", renderer); }

            afficherEnigme(en, renderer, font);
            
            // Score live
            char s_txt[32]; sprintf(s_txt, "Score: %d / %d", score, total_ques);
            SDL_Surface *ss = TTF_RenderText_Blended(font, s_txt, white);
            SDL_Texture *st = SDL_CreateTextureFromSurface(renderer, ss);
            SDL_Rect sr = {20, 20, ss->w, ss->h};
            SDL_RenderCopy(renderer, st, NULL, &sr);
            SDL_FreeSurface(ss); SDL_DestroyTexture(st);
        }
        else if (etat == 2) {
            SDL_RenderCopy(renderer, tMenu, NULL, NULL);
            SDL_Surface *sP = TTF_RenderText_Blended(font, "PUZZLE MODULE: WORK IN PROGRESS", red);
            SDL_Texture *tP = SDL_CreateTextureFromSurface(renderer, sP);
            SDL_Rect rP = {400 - sP->w/2, 280, sP->w, sP->h};
            SDL_RenderCopy(renderer, tP, NULL, &rP);
            SDL_RenderPresent(renderer);
            SDL_Delay(2000); etat = 0; 
            SDL_FreeSurface(sP); SDL_DestroyTexture(tP);
        }
        else if (etat == 3) {
            SDL_SetRenderDrawColor(renderer, 0, 0, 150, 255); // Bleu foncé
            SDL_RenderClear(renderer);
            char f_txt[64]; sprintf(f_txt, "SCORE FINAL : %d / 10", score);
            SDL_Surface *sf = TTF_RenderText_Blended(font, f_txt, white);
            SDL_Texture *tf = SDL_CreateTextureFromSurface(renderer, sf);
            SDL_Rect rf = {400 - sf->w/2, 280, sf->w, sf->h};
            SDL_RenderCopy(renderer, tf, NULL, &rf);
            SDL_RenderPresent(renderer);
            SDL_Delay(4000); continuer = 0;
        }

        SDL_RenderPresent(renderer);
    }

    if (quiz_initialized) libererEnigme(&en);
    SDL_DestroyTexture(tMenu);
    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();

    return 0;
}
