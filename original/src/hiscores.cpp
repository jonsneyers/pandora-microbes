#include "hiscores.h"


Scores::Scores() {}
Scores::Scores(const char *pack, int nb) {
	char lvlfilename[80];
	snprintf(lvlfilename,80,"levels/%s/scores-level%i",pack,nb);
	//printf("Loading scores for level %i/%i\n",pack,nb);
	initScores(lvlfilename);
}
void Scores::initScores(const char *lvlfilename) {
	hiscores.clear();
	FILE *fp = fopen(lvlfilename, "r");
	if (!fp) {
	    return;
	}
	Score s;
	char buff[80];
	while (!feof(fp)) {
		fgets(buff, 80, fp);
		for (int i=0; i<80; i++) {
		    if (buff[i]=='\n') buff[i]=0;
		    if (buff[i]==0) break;
		}
		buff[19]=0;
		strcpy(s.name,buff);
		fgets(buff, 80, fp);
		s.difficulty = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		s.waves = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		s.lives = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		s.energy = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		s.won = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		s.used_nonrt = strtol(buff,NULL,10);
		if (!feof(fp)) {
		    hiscores.push_back(s);
		//    printf("hiscore: %s\n",s.name);
		}
	}
	fclose(fp);
}

void Scores::saveScores(const char *pack, int nb) {
	char lvlfilename[80];
	snprintf(lvlfilename,80,"levels/%s/scores-level%i",pack,nb);
	FILE *fp = fopen(lvlfilename, "w+");
	if (!fp) {
	    throw Exiter("Could not open level score file for writing!");
	}

	for(unsigned int i=0; i<hiscores.size(); i++) {
		fprintf(fp,"%s\n",hiscores[i].name);
		fprintf(fp,"%i  // difficulty\n",hiscores[i].difficulty);
		fprintf(fp,"%i  // waves survived\n",hiscores[i].waves);
		fprintf(fp,"%i  // lives left\n",hiscores[i].lives);
		fprintf(fp,"%i  // energy left\n",hiscores[i].energy);
		fprintf(fp,"%i  // won?\n",hiscores[i].won);
		fprintf(fp,"%i  // used non-realtime / paths?\n",hiscores[i].used_nonrt);
	}
	fclose(fp);
}


bool Scores::isHiScore(Score s) {
	if (s.difficulty < 1) return false;
	for(unsigned int i=0; i<hiscores.size(); i++) {
	    if (s.difficulty == hiscores[i].difficulty) {
		if (s.won && !hiscores[i].won) return true;
		if (!s.won && hiscores[i].won) return false;
		if (!s.used_nonrt && hiscores[i].used_nonrt) return true;
		if (s.used_nonrt && !hiscores[i].used_nonrt) return false;
		if (s.waves > hiscores[i].waves) return true;
		if (s.waves < hiscores[i].waves) return false;
		if (!s.won && s.waves == hiscores[i].waves) return false;
		if (s.lives > hiscores[i].lives) return true;
		if (s.lives < hiscores[i].lives) return false;
		if (s.energy > hiscores[i].energy) return true;
		return false;
	    }
	}
	return true;
}
void Scores::addScore(Score s) {
	for(unsigned int i=0; i<hiscores.size(); i++) {
	    if (s.difficulty == hiscores[i].difficulty) {
		strcpy(hiscores[i].name,s.name);
		hiscores[i].won=s.won;
		hiscores[i].used_nonrt=s.used_nonrt;
		hiscores[i].lives=s.lives;
		hiscores[i].waves=s.waves;
		hiscores[i].energy=s.energy;
		return;
	    }
	}
	hiscores.push_back(s);
}
int Scores::stars(bool gold) {
    int stars=0;
    for(unsigned int i=0; i<hiscores.size(); i++) {
	if (hiscores[i].difficulty - 1 > stars && hiscores[i].won && (!gold || !hiscores[i].used_nonrt))
	    stars = hiscores[i].difficulty - 1;
    }
    return stars;
}
Score* Scores::hiScore(int diff) {
	for(unsigned int i=0; i<hiscores.size(); i++) {
	    if (diff == hiscores[i].difficulty) return &hiscores[i];
	}
	return NULL;
}
