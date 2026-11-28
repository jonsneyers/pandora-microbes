#ifndef ENEMY_H
#define ENEMY_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "util.h"




class Enemy {
public:
    int type;
    int hp, maxhp;
    int r,c;
    int dr,dc;
    float offset;
    float speed;
    int bonus;
    int unpredictable; // procent chance of random walk, don't make too high!
			// if < 0: mutated!
    bool swimmer;
    bool flyer;
    int aggressive; // amount of dmg done to any tower in range
    bool berserker;
    float range;
    Enemy();
//    Enemy(Level *l);
    void init(int row, int col);
};

inline void Enemy::init(int row, int col) {
    r=row;
    c=col;
    offset = 0;
    swimmer=false;
    flyer=false;
    unpredictable=0;
    aggressive=0;
    berserker=false;
    range=0;
}




class EnemyLoader {
public:
    Enemy enemy[128];
    char myname[200];
    char name[128][40];
    char desc[128][80];
    bool sprite[128];
    char types[128];
    char typenb[128];
    int nb_types;
    EnemyLoader(char *filename);
    void init(Enemy &e);
};


inline void EnemyLoader::init(Enemy &e) {
    int t=e.type;
    e.hp = enemy[t].hp;
    e.maxhp = enemy[t].maxhp;
    e.speed = enemy[t].speed;
    e.bonus = enemy[t].bonus;
    e.aggressive = enemy[t].aggressive;
    e.range = enemy[t].range;
    e.unpredictable = enemy[t].unpredictable;
    e.swimmer = enemy[t].swimmer;
    e.flyer = enemy[t].flyer;
    e.berserker = enemy[t].berserker;
}

#endif