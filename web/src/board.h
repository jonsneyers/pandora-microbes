#ifndef BOARD_H
#define BOARD_H
#include <vector>
#include <queue>
#include <math.h>
#include <stdlib.h>

#include "sdl12compat.h"
#include "SDL_image.h"
#include "SDL_gfx/SDL_gfxPrimitives.h"

#include "util.h"
#include "text.h"
#include "ui.h"
#include "enemy.h"
#include "level.h"
#include "sound.h"


struct Effect {
    int type;
    int x1, x2, y1, y2;
    int size;
    int bs;
    int dmg;
    int clock;
};

#define GHA 0
#define GHB 1
#define GHX 2
#define GHY 3
#define GHL 4
#define GHR 5
#define GHLB 6
#define GHRB 7
#define GHSEL 8
#define GHDU 9
#define GHDL 10
#define GHDR 11
#define GHDD 12
#define GHDLR 13
#define GHDA 14
#define GHSTART 15


class Game {
public:
    Level *level;
    std::vector<Enemy> enemy;
    EnemyLoader *el;
    ThingLoader *tl;
    int clock;
    int spawnclock;
    int wavewait;
    int currwave;
    int currenemy;
    std::vector<Enemy> wave;
    std::vector<Effect> effects;
    std::vector<Effect> boost_effects;
    int sr,sc;
    float fsr,fsc;
    int gold;
    bool show_paths;
    SDL_Surface *tiles;
    SDL_Surface *icons;
    SDL_Surface *basebg;
    SDL_Surface *base;
    SDL_Surface *infocache;
    SDL_Surface *overlay;
    SDL_Surface *controlsimg;
    SDL_Surface *guihints[42];
    float oposx, oposy;
    float odx, ody;
    int detail;
    bool design;
    bool eedit;
    char shortcuts[26];

    Game();
    ~Game() {
	if (level) delete level;
	if (el) delete el;
	if (tl) delete tl;
	if (tiles) SDL_FreeSurface(tiles);
	if (icons) SDL_FreeSurface(icons);
	if (basebg) SDL_FreeSurface(basebg);
	if (base) SDL_FreeSurface(base);
	if (infocache) SDL_FreeSurface(infocache);
	if (overlay) SDL_FreeSurface(overlay);
	if (controlsimg) SDL_FreeSurface(controlsimg);
    }
    bool loadlevel(const char *pack, int nb, Sound *sound);
    bool loadlevel(const char *pack, int nb);
    void initlevel(Sound *sound);
    void draw_board(SDL_Surface *surface, Text *text);
    int do_step(Sound *sound);
    void move(SDLKey k, Sound *sound);
    void move_released(SDLKey k, Sound *sound);
    void do_click(int x, int y, Sound *sound);
    void tower_offset(int x, int y);
    void sel_offset(int x, int y);
    int lives_left();
    bool used_nonrt;
    int speed;
    bool paused;
    char levelpack[20];
    int levelnb;
    bool redraw_base;
    bool realtime;
    bool position_after_build;
    float difficulty;
    bool redraw_baseinfo;
    int modechanged;
    int show_nub;
    int waitnubrepeat;
    bool confirmdestroy;
    void draw_enemy(SDL_Rect *re, SDL_Surface *surface, const Enemy &e);
    void draw_thing(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text);
    void clipsel();
    bool dead;
    int helpscreen;
    unsigned int seed;
    bool has_swimmers;
    bool has_flyers;
    bool has_swimflyers;
    bool has_mutated;
    bool has_mutatedswimmers;
    Uint32 mdrandnb;

    // web port: clickable side panel
    bool aiming;                 // next click on the map sets the selected unit's target area
    int panel_key(int x, int y); // key that a click on a panel button stands for (0 = none)
    int top_buttons(UIButton *b);
    int info_buttons(UIButton *b);
    int pause_buttons(UIButton *b);
    int buildmenu_y();


private:
    bool can_build_cache;
    int can_build_cache_c;
    int can_build_cache_r;
    bool buildmenu;
    bool buildpos;
    bool tinfo_changed;
    int buildsel;
    int buildopts;
    int *buildwhat;
    int gameover;
    void init();
    void init_help();
    void draw_base(SDL_Surface *surface, Text *text);
    void draw_helpscreen(SDL_Surface *surface, Text *text);
    void draw_unithelp(int *what, int opts, int &ypos, int xpos, int cost, SDL_Surface *surface, Text *text);
    void draw_baseinfo(SDL_Surface *surface, Text *text);
    void draw_thing_annotations(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text);
    void draw_rounded_thing(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text, int ttl, int ttr, int tbl, int tbr);
    void draw_selection(SDL_Rect &re, SDL_Surface *surface);
    void draw_nubselection(SDL_Surface *surface);
    void draw_effect(SDL_Surface *surface, const Effect &e);
    void draw_info(SDL_Surface *surface, const Thing &t, Text *text);
    void draw_buildmenu(SDL_Surface *surface, const Thing &t, Text *text);
    void draw_hpbar(SDL_Surface *surface, const Thing &t);
    void draw_path(SDL_Surface *surface, int r, int c, bool mutated, bool swimmer, bool o, bool h);
    void draw_eeditor(SDL_Surface *surface, Text *text);
    void start_build(Sound *sound);
    void quickbuild(int key, Sound *sound);
    void build(int what, Sound *sound);
    Uint32 mrand();
    Uint32 mrandnb;
    Uint32 mdrand();
    int cost(int type);
    int totalcost(int type);
    void heal();
    void destroy();
    void changemode(int mc, Sound *sound);
    void choosedir(Enemy &e);
    void pause();
    bool check_block_walls(float r1, float c1, float r2, float c2, bool tower);
    bool in_range(Thing &t, Enemy &e, float range, bool tower);
    bool in_range(Thing &t, Thing &e, float range);
    void hit(Thing &th, int t, Sound *sound, int times);
    int find_target(Thing &t, Sound *sound);
    bool unreachables(bool swimmer);
    bool canbuild();
    void calc_boost();
    void stopsound(Thing &t, Sound *sound);
    int spawntime();
    void setfsrc();
    void center_tower_offset();
    int next_enemy_pos(int cw, int ce);
    SDL_Rect otre;
    int WIGGLE_X, WIGGLE_Y, WIGGLE_XS, WIGGLE_YS;
    bool bX, bY, bB;
    bool bBused;
    char ui_label[4][40];

};

#endif