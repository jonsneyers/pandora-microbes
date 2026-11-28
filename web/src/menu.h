#ifndef MENU_H
#define MENU_H
#include <stdlib.h>
#include <math.h>
#include <sys/stat.h>

#include "sdl12compat.h"
#include "SDL_image.h"
#include "SDL_gfx/SDL_gfxPrimitives.h"

#include "util.h"
#include "sound.h"
#include "text.h"
#include "level.h"
#include "hiscores.h"
#include "ui.h"


#define MGHLEFT 1
#define MGHRIGHT 2
#define MGHLEFTRIGHT 3
#define MGHA 4
#define MGHB 5
#define MGHX 6
#define MGHY 7
#define MGHESC 8
#define MGHESCO 0
#define MGHSEL 9
#define MGHSELO 10

const char diffname[7][10] = {"Trivial", "Very easy", "Easy", "Normal", "Hard", "Very hard", "Insane"};

class Menu {
public:
    char lpname[MAX_LEVELPACKS][20];
    char lpdir[MAX_LEVELPACKS][20];
    char myname[60];
    // = {"Tutorial", "Microbes", "Gadgetoid", "Self-made", "Wesnoth", "Sci-fi"};
    int sel;
    int level, maxlvl;
    int levelpack, maxlvlpack;
    int pos, posd;
    bool playing;
    SDL_Surface *title;
    SDL_Surface *preview[5];
    SDL_Surface *tiles;
    SDL_Surface *texts[10];
    SDL_Surface *guihints[11];
    Level *llevel[5];
    ThingLoader *tl;
    int plevel, plevelpack;
    int diff;
    float previewd;
    int previewdir;
    bool fadein;

    // options
    bool options;
    bool realtime;
    bool bconfirm;
    bool paths;
    int musicvol;
    int fxvol;
    int speechvol;
    bool soundoptions;
    int detail;
    bool eedit;
    int rows, cols;
    int numwaves;
    int initp;
    int initgold;
    char leveltitle[80];
    bool menubg;

    bool info;
    bool design;
    bool design_options;
    bool saved;
    bool hiscores;
    bool replays;
    bool save_replay;
    int replay_slot;
    bool tempscores;
    
    int total_gold_stars;
    int total_silver_stars;

    Scores* scores;

    Menu();
    ~Menu() {
	SDL_FreeSurface(title);
	SDL_FreeSurface(preview[0]);
	SDL_FreeSurface(preview[1]);
	SDL_FreeSurface(preview[2]);
	SDL_FreeSurface(preview[3]);
	SDL_FreeSurface(preview[4]);
	SDL_FreeSurface(tiles);
	reset_texts();
	for (int i=0; i<5; i++)
	    if (llevel[i]) delete llevel[i];
	delete tl;
    }

    void draw_msg(SDL_Surface *surface, Text *text, const char *msg);
    void draw_msg_noflip(SDL_Surface *surface, Text *text, const char *msg);
    void draw_menu(SDL_Surface *surface, Text *text, Sound *sound);
    int move(SDLKey k, Sound *sound);
    int do_click(int x, int y, Sound *sound);
    void hover(int x, int y);
    int row_at(int x, int y);
    bool adjustable(int i, bool &l, bool &r);
    void reset_texts();
    void draw_preview(Text *text);
    void compute_total_stars();

private:
    float xoffset, yoffset;
    float X,Y;
    float SP;
    int BARH, W;
    bool speak_level;
    bool speak_levelpack;
    bool speak_diff;
    bool speak_fxvol;
    bool speak_speechvol;
    bool speak_detail;

    void draw_thing(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text, int i);
    inline void draw_rounded_thing(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text, int ttl, int ttr, int tbl, int tbr, int i);
    int nbopts();

};

#endif