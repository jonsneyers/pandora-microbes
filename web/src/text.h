#ifndef TEXT_H
#define TEXT_H
#include "SDL_ttf.h"
#include "sdl12compat.h"
#include "SDL_image.h"
#include "util.h"

class Text {
public:
    TTF_Font *huge;
    TTF_Font *big;
    TTF_Font *story;
    TTF_Font *small;
    TTF_Font *tiny;

    Text();
    ~Text() {
	TTF_CloseFont(huge);
	TTF_CloseFont(big);
	TTF_CloseFont(story);
	TTF_CloseFont(small);
	TTF_CloseFont(tiny);
    }
    void drawtext(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f);
    void drawtext_c(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f);
    int drawtext_cx(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f);
    void drawtext_r(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f);
    void drawtext_cc(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f);
    SDL_Surface* rendertext(const char * t, SDL_Color c, TTF_Font *f);
    void drawrenderedtext_cc(SDL_Surface *text, SDL_Surface *surf, int x, int y);
    void drawrenderedtext_lc(SDL_Surface *text, SDL_Surface *surf, int x, int y);
    void drawrenderedtext_r(SDL_Surface *text, SDL_Surface *surf, int x, int y);
};

#endif