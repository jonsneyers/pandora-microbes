#ifndef HISCORES_H
#define HISCORES_H
#include <vector>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "util.h"

class Score {
public:
    int difficulty;
    int waves;
    int energy;
    int lives;
    bool won;
    bool used_nonrt;
    char name[20];
};

class Scores {
public:
    std::vector<Score> hiscores;

    Scores();
    Scores(const char *pack, int nb);
    void initScores(const char *lvlfilename);
    ~Scores() {
	hiscores.clear();
    }

    void saveScores(const char *pack, int nb);
    bool isHiScore(Score s);
    void addScore(Score s);
    int stars(bool gold);
    Score* hiScore(int diff);
};




#endif