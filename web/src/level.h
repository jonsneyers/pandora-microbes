#ifndef LEVEL_H
#define LEVEL_H
#include <vector>
#include <queue>
#include <stdlib.h>
#include "util.h"
#include "enemy.h"


#define GRID 32
#define GRIDP 12
// max nb of enemylocs
#define NB_ENEMYLOCS 16
#define NB_DESTS 16
#define INFDIST 100000

#define INFOWIDTH 160

#define RANGE_MODE1 2.5
#define RANGE_MODE6 1.25

class Thing {
public:
    int type; // actually char
    int origtype;

    int dr, dc; // direction towards destination
    int sdr, sdc; // direction towards destination for swimmers
    int mdr, mdc; // direction towards destination for mutated
    int msdr, msdc; // direction towards destination for mutated swimmers
    float mdmg; // estimated dmg/s (used in mutated calculations)
    int odr, odc; // direction towards destination (without towers)
    int osdr, osdc; // direction towards destination for swimmers (without towers)
    float dist; // distance to destination (only used during path computation)
    int r,c;  // my location (redundant)

    int hp;    // for towers, or nb lives
    int target;
    int targettype;
    int exp;
    int mode;
    int soundchannel; // to remember looped sound fx channel nb
    float roff,coff;
    float boost;
    float oldboost;
    int building;  // tower is under construction for N more frames


    Thing() {type=' '; origtype=' '; dr=dc=sdr=sdc=mdr=mdc=msdr=msdc=0; dist=0; r=c=0; target=-1; mode=0; soundchannel=-1; hp=0; oldboost=boost=1; building=0; roff=coff=0; mdmg=0; targettype=0; exp=0;}

};

class ThingLoader {
public:
    Thing thing[128];
    int nb_towers;
    int ib[20];
    int ibs;
    int ldib[20];
    int ldibs;
    char myname[200];
    char name[128][40];
    char desc[128][80];
    int initial_hp[128];
    bool canbuild[128];
    bool canwalk[128];
    bool canswim[128];
    bool onlyhitswalk[128];
    bool onlyhitsswim[128];
    bool istower[128];
    bool can_upgrade[128];
    int upgrade[128][20];
    int upgradenb[128];
    float brange[128];
    int bdmg[128];
    int cost[128];
    int sell_value[128];
    int bs[128];
    int bhealing[128];
    float bslowing[128];
    float bboosting[128];
    float bonus[128];
    int regen[128];
    int maxmode[128];
    int buildingtime[128];
    bool blocks_enemy_attacks[128];
    bool blocks_tower_attacks[128];
    int mintargetmaxhp[128];
    bool memory[128];
    float expfactor[128];
    int totalcost[128];
    bool exists[128];

    ThingLoader(char *filename);
    int maxhp(const Thing &t);
    float dmg(const Thing &t);
    float regeneration(const Thing &t);
    float healing(const Thing &t);
    float boosting(const Thing &t);
    float slowing(const Thing &t);
    float range(const Thing &t);
    void compute_totalcost(int t, int c);
};

inline int ThingLoader::maxhp(const Thing &t) {
    return initial_hp[t.type]*t.boost;
}
inline float ThingLoader::dmg(const Thing &t) {
    float d=bdmg[t.type]*(t.boost?t.boost:1);
    d += d*t.exp*expfactor[t.type];
    if (t.mode == 1) d /= 2;
    if (t.mode == 6) d /= 2;
    return d; //+t.extradmg;
}
inline float ThingLoader::regeneration(const Thing &t) {
    float d=regen[t.type]*(t.boost?t.boost:1);
    if (t.mode == 1) d = d*2/3;
    return d; //+t.extradmg;
}
inline float ThingLoader::range(const Thing &t) {
    float r=brange[t.type];
    if (t.mode == 1) r *= RANGE_MODE1;
    if (t.mode == 6) r *= RANGE_MODE6;
    return r;
}
inline float ThingLoader::boosting(const Thing &t) {
    float b=bboosting[t.type];
    if (t.mode == 1) b /= 2;
    return b;
}
inline float ThingLoader::slowing(const Thing &t) {
    float s=bslowing[t.type]*t.boost;
    if (!s) return 0;
    if (t.mode == 1) s = 1+(s-1)/2;
    if (t.mode == 6) s = 1+(s-1)/2;
    return s;
}
inline float ThingLoader::healing(const Thing &t) {
    float h=bhealing[t.type]*t.boost;
    if (t.mode == 1) h /= 2;
    return h;
}




class Level {
public:
    int rows;
    int cols;
    std::vector<Thing> map;
    int x,y; // position on the screen
    int w,h; // size of level
    int r0,c0; // visible first row,col
    int rf,cf; // visible first row,col
    int nb_dests;
    int destr[NB_DESTS], destc[NB_DESTS];  // location of destinations
    int nb_e_locs;
    int e_initr[NB_ENEMYLOCS];
    int e_initc[NB_ENEMYLOCS];
    std::vector<Enemy> wave;
    int wavesource[300];
    int sizewave;
    int numwaves;
    int initgold;
    int initp;
    char title[80];
    char bgmusic[200];
    char tiles[200];
    char bg[200];
    char sounds[200];
    char enemy_specs[200];
    char techtree[200];
    bool loaded;
    bool resizeablelevel;
    Thing invalid;


    Level(const char *pack, int nb, bool resizeable);
    ~Level() {
	wave.clear();
	map.clear();
    }
    void initsize();
    void saveLevel(const char *pack, int nb);
    void compute_paths(ThingLoader *tl);
    void initpaths(ThingLoader *tl);
/*    Thing& operator()(int r, int c) {
//        if (r >= rows || r < 0 || c >= cols || c < 0) return NULL;
        return map[r*cols + c];
    }*/
    Thing& m(int r, int c) {
	//if (!loaded) throw Exiter("Level not loaded and trying to access its map!");
        if (r >= rows || r < 0 || c >= cols || c < 0) return invalid;
        if (resizeablelevel)
          return map[r*25 + c];
        else
          return map[r*cols + c];
    }
    void compute_paths(bool mutated, bool swimmer,ThingLoader *tl);
    bool canwalk(ThingLoader *tl, bool canswim, int r, int c) {
	if (r < 0 || c < 0) return false;
	if (r >= rows || c >= cols) return false;
	if (tl->istower[m(r,c).type] && m(r,c).hp == 0) return true;
//	if (tl->istower[m(r,c).type]) return false;
        return (tl->canwalk[m(r,c).type]&&tl->canwalk[m(r,c).origtype])
            || (canswim && tl->canswim[m(r,c).type]);
    }
};




#endif