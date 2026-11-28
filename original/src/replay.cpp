#include "replay.h"


Replay::Replay(Game *g) {
	game = g;
	reset();
}
void Replay::reset() {
	re.clear();
	realtime = game->realtime;
	position_after_build = game->position_after_build;
	show_paths = game->show_paths;
	difficulty = game->difficulty;
	for (int i='a'; i<='z'; i++) {
		shortcuts[i-'a'] = game->shortcuts[i-'a'];
	}
}
void Replay::saveReplay(int slot) {
	char lvlfilename[80];
	snprintf(lvlfilename,80,"replays/%i",slot);
	FILE *fp = fopen(lvlfilename, "w+");
	if (!fp) {
	    return;
	}
	fprintf(fp,"%s\n",game->levelpack);
	fprintf(fp,"%i // Level number\n",game->levelnb);
	fprintf(fp,"%i // Realtime\n",realtime);
	fprintf(fp,"%i // Build confirmation\n",position_after_build);
	fprintf(fp,"%i // Show paths\n",show_paths);
	fprintf(fp,"%f // Difficulty\n",difficulty);
	fprintf(fp,"%i // Replay length (in frames)\n",game->clock);
	fprintf(fp,"%u // Random seed\n",game->seed);
	fprintf(fp,"V002  // replay format version\n");
	for (int i='a'; i<='z'; i++) {
		fprintf(fp, "%c%c  // shortcut\n", (char) i, (char) shortcuts[i-'a']);
	}
	fprintf(fp,"START  // event log start\n");

	for (unsigned int i=0; i<re.size(); i++) {
	    fprintf(fp,"%i %i %i %i\n",re[i].frame,re[i].type,re[i].x,re[i].y);
	}
	fclose(fp);
}
void Replay::loadReplay(int slot) {
	char lvlfilename[80];
	snprintf(lvlfilename,80,"replays/%i",slot);
	re.clear();
	FILE *fp = fopen(lvlfilename, "r");
	if (!fp) {
	    length = 0;
	    return;
	}
	ReplayEvent e;
	char buff[200];
	char *b2;
	char *b3;
	fgets(buff, 200, fp);
	char pack[20];
	for (unsigned int i=0; i<20; i++) {
	    if(buff[i] == '\n') {
		pack[i] = 0;
		break;
	    }
	    pack[i]=buff[i];
	}
	pack[20]=0;
	fgets(buff, 200, fp);
	int levelnb = strtol(buff,NULL,10);
	game->loadlevel(pack,levelnb);
	fgets(buff, 200, fp);
	game->realtime = realtime = strtol(buff,NULL,10);
	fgets(buff, 200, fp);
	game->position_after_build = position_after_build = strtol(buff,NULL,10);
	fgets(buff, 200, fp);
	game->show_paths = show_paths = strtol(buff,NULL,10);
	fgets(buff, 200, fp);
	game->difficulty = difficulty = strtof(buff,NULL);
	fgets(buff, 200, fp);
	length = strtol(buff,NULL,10);
	fgets(buff, 200, fp);
	game->seed = strtol(buff,NULL,10);
	//srand(game->seed);   // not used
	game->mdrandnb=game->seed;
	
	format_version=1;
	while (!feof(fp)) {
		fgets(buff, 200, fp);
		if (buff[0] == 'V') {
		    // new replay format
		    format_version=strtol(&buff[1],NULL,10);
		    printf("replay format: %i\n", format_version);
		    while (buff[0] != 'S') {
			fgets(buff, 80, fp);
			if (buff[0]>='a' && buff[0]<='z') {
			    game->shortcuts[buff[0]-'a']=buff[1];
//			    help->shortcuts[buff[0]-'a']=buff[1];
			}
		    }
		    fgets(buff, 200, fp);
		}
		e.frame = strtol(buff,&b2,10);
		e.type = strtol(b2,&b3,10);
		e.x = strtol(b3,&b2,10);
		e.y = strtol(b2,NULL,10);
		if (!feof(fp)) {
		    re.push_back(e);
		}
	}
	fclose(fp);
}

void Replay::event(int frame, int type, int x, int y) {
	ReplayEvent e;
	e.frame = frame;
	e.type = type;
	e.x=x;
	e.y=y;
	re.push_back(e);
}
