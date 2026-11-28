#ifndef REPLAY_H
#define REPLAY_H
#include <vector>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "util.h"
#include "board.h"
#include "menu.h"

class ReplayEvent {
public:
    int frame;
    int type; // 0=key, 1=click, 2=nub0, 3=nub1, 4=menuchange
    int x;
    int y;
};

class Replay {
public:
    std::vector<ReplayEvent> re;
    Game *game;
    Menu *menu;
    bool realtime;
    bool position_after_build;
    bool show_paths;
    float difficulty;
    int length;
    int format_version;

    char shortcuts[26];

    Replay(Game *g);
    void saveReplay(int slot);
    void loadReplay(int slot);
    ~Replay() {
	re.clear();
    }
    void event(int frame, int type, int x, int y);
    void reset();
};




#endif