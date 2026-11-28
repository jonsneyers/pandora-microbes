#include "text.h"


Text::Text() {
	if(TTF_Init()) throw Exiter(TTF_GetError());
	huge=TTF_OpenFont("/usr/share/fonts/truetype/LiberationSans-Regular.ttf",64);
	if (!huge) throw Exiter("Font not found!");
	big=TTF_OpenFont("/usr/share/fonts/truetype/LiberationSans-Regular.ttf",32);
	if (!big) throw Exiter("Font not found!");
	small=TTF_OpenFont("/usr/share/fonts/truetype/LiberationSans-Regular.ttf",18);
	if (!small) throw Exiter("Font not found!");
	story=TTF_OpenFont("/usr/share/fonts/truetype/LiberationSans-Bold.ttf",32);
	if (!story) throw Exiter("Font not found!");
	tiny=TTF_OpenFont("/usr/share/fonts/truetype/LiberationSans-Regular.ttf",12);
	if (!tiny) throw Exiter("Font not found!");
}

void Text::drawtext(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f) {
    SDL_Surface *text;
    text = TTF_RenderText_Blended(f, t, c);
    if (!text) return; //throw Exiter("No text surface, empty string?");
    SDL_Rect re;
    re.x = x;
    re.y = y;
    re.w = text->w;
    re.h = text->h;
    SDL_BlitSurface(text,NULL,surf,&re);
    SDL_FreeSurface(text);
}
void Text::drawtext_c(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f) {
    if (y>SCREENHEIGHT) return;
    if (y<-20) return;
    SDL_Surface *text;
    text = TTF_RenderText_Blended(f, t, c);
    if (!text) return; //throw Exiter("No text surface, empty string?");
    SDL_Rect re;
    re.x = x - text->w/2;
    re.y = y;
    re.w = text->w;
    re.h = text->h;
    SDL_BlitSurface(text,NULL,surf,&re);
    SDL_FreeSurface(text);
}
int Text::drawtext_cx(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f) {
    if (y>SCREENHEIGHT) return 0;
    if (y<-20) return 0;
    SDL_Surface *text;
    text = TTF_RenderText_Blended(f, t, c);
    if (!text) return 0; //throw Exiter("No text surface, empty string?");
    SDL_Rect re;
    re.x = x - text->w/2;
    re.y = y;
    re.w = text->w;
    re.h = text->h;
    SDL_BlitSurface(text,NULL,surf,&re);
    SDL_FreeSurface(text);
    return re.x;
}
void Text::drawtext_r(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f) {
    if (y>SCREENHEIGHT) return;
    if (y<-20) return;
    SDL_Surface *text;
    text = TTF_RenderText_Blended(f, t, c);
    if (!text) return; //throw Exiter("No text surface, empty string?");
    SDL_Rect re;
    re.x = x - text->w;
    re.y = y;
    re.w = text->w;
    re.h = text->h;
    SDL_BlitSurface(text,NULL,surf,&re);
    SDL_FreeSurface(text);
}
SDL_Surface* Text::rendertext(const char * t, SDL_Color c, TTF_Font *f) {
/*    SDL_Surface *tmp = TTF_RenderText_Blended(f, t, c);
    SDL_Surface *r = SDL_DisplayFormatAlpha(tmp);
    SDL_FreeSurface(tmp);
    return r;*/
    return TTF_RenderText_Blended(f, t, c);
}
void Text::drawrenderedtext_cc(SDL_Surface *text, SDL_Surface *surf, int x, int y) {
    if (!text) return; //throw Exiter("No text surface, empty string?");
    SDL_Rect re;
    re.x = x - text->w/2;
    re.y = y - text->h/2;
    re.w = text->w;
    re.h = text->h;
    SDL_BlitSurface(text,NULL,surf,&re);
}
void Text::drawrenderedtext_r(SDL_Surface *text, SDL_Surface *surf, int x, int y) {
    if (!text) return; //throw Exiter("No text surface, empty string?");
    SDL_Rect re;
    re.x = x - text->w;
    re.y = y;
    re.w = text->w;
    re.h = text->h;
    SDL_BlitSurface(text,NULL,surf,&re);
}
void Text::drawrenderedtext_lc(SDL_Surface *text, SDL_Surface *surf, int x, int y) {
    if (!text) return; //throw Exiter("No text surface, empty string?");
    SDL_Rect re;
    re.x = x;
    re.y = y - text->h/2;
    re.w = text->w;
    re.h = text->h;
    SDL_BlitSurface(text,NULL,surf,&re);
}
void Text::drawtext_cc(const char * t, SDL_Surface *surf, int x, int y, SDL_Color c, TTF_Font *f) {
    SDL_Surface *text;
    text = TTF_RenderText_Blended(f, t, c);
//    text = TTF_RenderText_Solid(f, t, c);
    if (!text) return; //throw Exiter("No text surface, empty string?");
    SDL_Rect re;
    re.x = x - text->w/2;
    re.y = y - text->h/2;
    re.w = text->w;
    re.h = text->h;
    SDL_BlitSurface(text,NULL,surf,&re);
    SDL_FreeSurface(text);
}




