#ifndef STORY_H
#define STORY_H
#include <stdlib.h>
#include <math.h>

#include "sdl12compat.h"
#include "SDL_image.h"
#include "SDL_gfx/SDL_gfxPrimitives.h"

#include "util.h"
#include "sound.h"
#include "text.h"
#include "board.h"

#define MAXLINES 120
class Story {
public:
    char txt[MAXLINES][80];
    char credits[MAXLINES][80];
    int pos;
    float offset;
    int maxpos;
    int maxposc;
    int fc;
    SDL_Surface *title;
    int briefing;
    int max_briefing;
    bool newbriefings;


    int draw_story(SDL_Surface *surface, Text *text, Sound *sound);
    int draw_credits(SDL_Surface *surface, Text *text, Sound *sound);
    bool draw_briefing(SDL_Surface *surface, Text *text, Sound *sound, Game *game);
    // web port: clickable buttons
    int briefing_buttons(UIButton *b);
    int briefing_key(int x, int y);  // key a click in the briefing stands for

    Story();
};

#endif