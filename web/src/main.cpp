/*
    Pandora Microbes
    Copyright (C) 2012  Jon Sneyers

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <signal.h>
#ifndef __EMSCRIPTEN__
#include <execinfo.h>
#endif
#include <sys/stat.h>
#include <unistd.h>

#include "sdl12compat.h"

#include "util.h"
#include "text.h"
#include "board.h"
#include "sound.h"
#include "menu.h"
#include "story.h"
#include "hiscores.h"
#include "replay.h"


#define VERSION 1.03
#define VERSIONSTR "1.0"

const int delay = 32; //1000/FPS;
//const int delay = 200; //1000/FPS;


SDL_Surface *Screen = NULL;
Text *text;
Game *game;
Sound *sound;
Story *story;
Scores *scores = NULL;
Replay *replay;
unsigned int replay_pos = 0;

SDL_Joystick *nub0 = NULL;
SDL_Joystick *nub1 = NULL;
int nub0idx=0;
int nub1idx=0;


Game *help;
Game *menubg;
bool showhelp = false;
bool showmenu = true;
bool playing = false;
bool showstory = false;
bool sawstory = false;
bool credits = false;
bool showbriefing = false;
bool showedbriefing = false;
bool make_screenshot = false;
bool make_video = false;
bool playback = false;
int playback_speed = 1;
Menu *menu;
int lvlnb = 1;
int NB_LVLPACKS=MAX_LEVELPACKS;
int maxlvl[MAX_LEVELPACKS] = {1,1,0,0,0,0,0,0};
int lvlpack = 1;
int oldspeed = 1;
int screenshotnb=0;
int max_briefing=-1;

static const SDL_Color white = {255,255,255};

bool startnext=false;
int levelpackchanged=0;
int fade=0;
bool arrowdown[4] = {false, false, false, false};
int arrowrepeat=0;


void save() {
	FILE *fp = fopen("save/savefile", "w+");
	if (fp) {
	    fprintf(fp, "v1.03   // save file version\n"); // VERSIONSTR);
//	    fprintf(fp, "  // Pandora Microbes version number\n");
	    fprintf(fp, "%d  // real time mode\n", menu->realtime);
	    fprintf(fp, "%d  // build confirmation\n", menu->bconfirm);
	    fprintf(fp, "%d  // show paths\n", menu->paths);
	    fprintf(fp, "%d  // music volume\n", menu->musicvol);
	    fprintf(fp, "%d  // sound fx volume\n", menu->fxvol);
	    fprintf(fp, "%d  // level pack\n", lvlpack);
	    fprintf(fp, "%d  // level\n", menu->level);
	    fprintf(fp, "%d  // difficulty\n", menu->diff);
	    fprintf(fp, "%d  // speech volume\n", menu->speechvol);
	    fprintf(fp, "%d  // don't show story at startup\n", sawstory);
	    fprintf(fp, "%d  // graphics detail level\n", menu->detail);
	    fprintf(fp, "%d  // menu background\n", menu->menubg);
	    fprintf(fp, "%s\n", menu->myname);
	    fprintf(fp, "%d  // max briefing\n", max_briefing);
	    for(int i=0; i<NB_LVLPACKS; i++) {
		if (i==SELF_MADE)
		  fprintf(fp, "%d  // self made levels unlocked\n", maxlvl[i]);
		else
		  fprintf(fp, "%d  // max level in level pack %d (%s)\n", maxlvl[i],i,menu->lpname[i]);
	    }
	    fclose(fp);
	}
 	else {
 		printf("Unable to write savefile!\n");
 	}
	menu->maxlvl = maxlvl[lvlpack];
	fp = fopen("save/shortcuts", "w+");
	if (!fp) {
	    printf("Unable to write shortcuts file!\n");
	} else {
	    for (int i='a'; i<='z'; i++) {
		if (//i != 's' && i != 'c' && i != 'p' && 
		    game->shortcuts[i-'a'] != ' ')
		    fprintf(fp, "%c%c\n", (char) i, (char) game->shortcuts[i-'a']);
	    }
	}
	fclose(fp);
}
bool new_max_briefing() {
    int mb = 1;
    if (maxlvl[1]>1) mb = 3;
    if (maxlvl[1]>2) mb = 8;
    if (maxlvl[1]>3) mb = 11;
    if (maxlvl[1]>4) mb = 12;
    if (maxlvl[2]>0) mb = 14;
    if (maxlvl[2]>2) mb = 16;
    if (maxlvl[2]>3) mb = 17;
    if (maxlvl[3]>0) mb = 19;
    if (maxlvl[3]>1) mb = 20;
    if (maxlvl[3]>2) mb = 21;
    if (maxlvl[4]>0) mb = 24;
    if (maxlvl[4]>1) mb = 26;
    if (maxlvl[4]>3) mb = 27;
    if (maxlvl[4]>8) mb = 28;
    if (mb>max_briefing) {
	story->briefing=max_briefing+1;
	max_briefing=mb;
	story->max_briefing=mb;
	story->newbriefings=true;
	return true;
    } else return false;
}

void load() {
	FILE *fp = fopen("levelpacks", "r");
	int i=0;
	while(!feof(fp)) {
	    fgets(menu->lpname[i], 20, fp);
	    for (int j=0; j<20; j++) {
		    if (menu->lpname[i][j]=='\n') menu->lpname[i][j]=0;
		    if (menu->lpname[i][j]==0) break;
	    }
	    fgets(menu->lpdir[i], 20, fp);
	    for (int j=0; j<20; j++) {
		    if (menu->lpdir[i][j]=='\n') menu->lpdir[i][j]=0;
		    if (menu->lpdir[i][j]==0) break;
	    }
	    i++;
	    if (i>19) break;
	}
	NB_LVLPACKS=i;
	printf("%i level packs\n",i);
	fclose(fp);
	fp = fopen("save/savefile", "r");
	int maxlvlpack=1;
	const int newpos[10] = {1, 2, 5, 0, 3, 7, 9, 6, 4, 8};
	if (!fp) {
	    for(int i=0; i<NB_LVLPACKS; i++) maxlvl[i] = 0;
	    maxlvl[SELF_MADE] = 100;
	    maxlvl[1] = 1;
//	    new_max_briefing();
	} else {
	    char buff[80];
	    if (!feof(fp)) {
		fgets(buff, 80, fp);
		float sfversion=-1;
		if(buff[0]=='v') {
		  if (!feof(fp)) sfversion = strtof(buff+1,NULL);
		}
		printf("Save file version %f\n",sfversion);
		if (sfversion==-1) {
		    printf("Old save file, attempt to load...\n");
		    for(int i=0; i<4; i++) {
			int j = newpos[i];
			if (!feof(fp)) {
			 if (i>0) fgets(buff, 80, fp);
			 if (!feof(fp)) maxlvl[j] = strtol(buff,NULL,10);
			 if (maxlvl[j] && j>maxlvlpack) maxlvlpack=j;
			 if (j==SELF_MADE) {
			   if (maxlvl[j]) {
			     maxlvl[4]=1;
			     maxlvl[5]=1;
			     maxlvl[6]=1;
			     maxlvl[7]=1;
			     maxlvl[8]=1;
			   }
			   maxlvl[j]=100;
			 }
			} else {
			 maxlvl[j] = 0;
			}
			printf("Level pack %s: max lvl=%i\n",menu->lpname[j],maxlvl[j]);
		    }
		    if (maxlvlpack>=3) maxlvlpack=NB_LVLPACKS-1;
		    strcpy(menu->myname,"my name");
		}
		if (sfversion>VERSION) {
		    printf("Save file for newer version of Microbes, please update! (this is strange)\n");
		    throw Exiter("outdated version");
		}
		
		fgets(buff, 80, fp);
		if (!feof(fp)) menu->realtime = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) menu->bconfirm = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) menu->paths = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) menu->musicvol = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) menu->fxvol = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) lvlpack = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) lvlnb = strtol(buff,NULL,10);
		menu->level = lvlnb;
		fgets(buff, 80, fp);
		if (!feof(fp)) menu->diff = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) menu->speechvol = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) sawstory = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		if (!feof(fp)) menu->detail = strtol(buff,NULL,10);
		if (sfversion>=1) {
		  fgets(buff, 80, fp);
		  if (!feof(fp)) menu->menubg = strtol(buff,NULL,10);
		}
		if (sfversion>=1.01f) {
		  fgets(buff, 80, fp);
		  for (int i=0; i<80; i++) {
		    if (buff[i]=='\n') buff[i]=0;
		    if (buff[i]==0) break;
		  }
		  buff[19]=0;
		  strcpy(menu->myname,buff);
		  printf("Name: \"%s\"\n",buff);
		} else {
		  strcpy(menu->myname,"my name");
		}
		if (sfversion>=1.03f) {
		  fgets(buff, 80, fp);
		  if (!feof(fp)) max_briefing = strtol(buff,NULL,10);
		}
		story->max_briefing = max_briefing;
	        if (sfversion>0) {
	         for(int i=0; i<NB_LVLPACKS; i++) {
		  int j=i;
		  if (sfversion<1.02f) {
		    // need to reorder level packs
			if (i<10) j = newpos[i];
		  }
		  if (!feof(fp)) {
		    fgets(buff, 80, fp);
		    if (!feof(fp)) maxlvl[j] = strtol(buff,NULL,10);
		    if (maxlvl[j] && j>maxlvlpack) maxlvlpack=j;
		    if (j==SELF_MADE) maxlvl[j]=100;
		  } else {
		    maxlvl[j] = 1;
		  }
		  printf("Level pack %s: max lvl=%i\n",menu->lpname[j],maxlvl[j]);
	         }
	        }
	    }
	    fclose(fp);
	}
	menu->maxlvl = maxlvl[lvlpack];
	menu->maxlvlpack = maxlvlpack;
	menu->levelpack = lvlpack;
	if (sound) sound->volume(menu->musicvol,menu->fxvol,menu->speechvol);
	
	fp = fopen("save/shortcuts", "r");
	if (!fp) {
	    printf("No shortcuts file found.\n");
	    game->shortcuts['m'-'a']='T';
	    game->shortcuts['o'-'a']='F';
	} else {
	    char buff[80];
	    while (!feof(fp)) {
		fgets(buff, 80, fp);
		if (buff[0]>='a' && buff[0]<='z') {
		    game->shortcuts[buff[0]-'a']=buff[1];
		    help->shortcuts[buff[0]-'a']=buff[1];
		}
	    }
	    fclose(fp);
	}
	//new_max_briefing();
#ifdef __EMSCRIPTEN__
	// guard against a corrupted save file
	if (menu->diff < 0 || menu->diff > 6) menu->diff = 2;
	if (menu->musicvol < 0 || menu->musicvol > 128) menu->musicvol = 80;
	if (menu->fxvol < 0 || menu->fxvol > 128) menu->fxvol = 80;
	if (menu->speechvol < 0 || menu->speechvol > 128) menu->speechvol = 80;
	if (menu->detail < 0 || menu->detail > 3) menu->detail = 3;
	if (lvlpack < 0 || lvlpack >= NB_LVLPACKS) lvlpack = 1;
	if (sound) sound->volume(menu->musicvol,menu->fxvol,menu->speechvol);
#endif
	printf("Done loading settings.\n");
}
void skipdelay(int d) {
    return; // no delays
}
void realskipdelay(int d) {
    int i=0;
    SDL_Event e;
//    while (SDL_PollEvent(&e)) {} // clear buffers
    while(i<d) {
       if (SDL_PollEvent(&e) && e.type != SDL_KEYUP) break;
       SDL_Delay(50);
       i+=50;
    }
    while (SDL_PollEvent(&e)) {} // clear buffers
}

void initdesignmenu() {
	menu->rows = game->level->rows;
	menu->cols = game->level->cols;
	menu->numwaves = game->level->numwaves;
	menu->initp = game->level->initp;
	menu->initgold = game->level->initgold;
	strcpy(menu->leveltitle,game->level->title);
	menu->plevelpack = -1;  // force preview redraw
}
void do_key(SDLKey k, int onoff);
void loadlevel() {
	replay->reset();
	playback_speed = 1;
	char msg[80];
	if (menu->design) {
		snprintf(msg,80,"Level Editor");
		menu->draw_msg(Screen,text,msg);
		game->design = true;
	} else snprintf(msg,80,"Level %i",lvlnb);
//	menu->draw_msg(Screen,text,msg);
	if (!game->loadlevel(menu->lpdir[lvlpack],lvlnb)) {
	    if (menu->design) {
		if (game->level->nb_e_locs && game->level->nb_dests) {
	          game->loadlevel(menu->lpdir[SELF_MADE],999);
	        } else {
	          game->level->loaded=true;
	        }
		game->initlevel(sound);
		initdesignmenu();
		return;
	    } else if (lvlpack == SELF_MADE) {
		if (game->level->nb_e_locs == 0) {
	         menu->draw_msg(Screen,text,"Error: no infection");
	         if (sound) sound->speak("This level is invalid, there are no microbes.");
		} else if (game->level->nb_dests == 0) {
	         menu->draw_msg(Screen,text,"Error: no lives");
	         if (sound) sound->speak("This level is invalid, there is no defend spot.");
		} else {
	         menu->draw_msg(Screen,text,"Empty level slot");
	         if (sound) sound->speak("First save a level to this slot.");
		}
		SDL_Delay(1000);
	    } else {
	      menu->draw_msg(Screen,text,"You won!");
	      if (sound) sound->speak("Congratulations, you won!");
	      menu->level = --lvlnb;
	    }
	    skipdelay(3000);
	    playing=false;
	    showmenu=true;
	    menu->playing = false;
	    if (sound) sound->playmusic(MENUMUSIC);
	    return;
	} else {
//	    SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,100,100,100));
	    if (menu->design) {
		game->initlevel(sound);
		initdesignmenu();
		return;
	    }
	    menu->draw_msg_noflip(Screen,text,msg);
	    snprintf(msg,80,"\"%s\"",game->level->title);
	    text->drawtext_cc(msg,Screen,400,300,white,text->big);
	    SDL_Flip(Screen);
	    game->initlevel(sound);
	    if (game->level->nb_dests == -1) {
	        menu->draw_msg(Screen,text,"Error: no path");
	        if (sound) sound->speak("This level is invalid, there is no path to a defend spot.");
		skipdelay(3000);
		playing=false;
		showmenu=true;
		menu->playing = false;
		if (sound) sound->playmusic(MENUMUSIC);
	        return;
	    }
	    snprintf(msg,80,"%s",game->level->title);
	    if (sound) sound->speak(msg);
//	    skipdelay(3000);
	}
	if (lvlnb>maxlvl[lvlpack]) {
	    maxlvl[lvlpack] = lvlnb;
	    save();
	}
	if (new_max_briefing()) showbriefing=true;
	if (lvlnb==5 && menu->maxlvlpack>SELF_MADE && maxlvl[lvlpack+1]==0) {
	    if (maxlvl[lvlpack+1] == 0)
	      maxlvl[lvlpack+1] = 1;
	    menu->maxlvlpack=lvlpack+1;
	    if (menu->maxlvlpack==5) {
		for (int i=6; i<NB_LVLPACKS; i++) {
		  maxlvl[i] = 1;
		  menu->maxlvlpack=i;
		}
	        snprintf(msg,80,"Unlocked all campaigns!");
	    } else {
	        snprintf(msg,80,"Unlocked: %s!",menu->lpname[lvlpack+1]);
	    }

	    menu->draw_msg(Screen,text,msg);
	    save();
	    if (sound) sound->speak(msg);
	    realskipdelay(3000);
	    lvlpack=lvlpack+1;
	    menu->levelpack=lvlpack;
	    lvlnb = menu->level = 1;
	    playing=false;
	    showmenu=true;
	    menu->playing = false;
	    if (sound) sound->playmusic(MENUMUSIC);
	}
}

void updatehelpshortcuts() {
	for (int i=0; i<26; i++) 
		help->shortcuts[i] = game->shortcuts[i];
}

void menu_action(int r) {
    if (playing) {
	if (game->realtime != menu->realtime)
	    replay->event(game->clock,4,0,menu->realtime);
	if (game->position_after_build != menu->bconfirm)
	    replay->event(game->clock,4,1,menu->bconfirm);
	if (game->show_paths != menu->paths)
	    replay->event(game->clock,0,K1_SPACE,1);
    }
    game->realtime = menu->realtime;
    game->position_after_build = menu->bconfirm;
    game->show_paths = menu->paths;
    game->detail = help->detail = menubg->detail = menu->detail;
    game->design = menu->design;
    if (sound) sound->volume(menu->musicvol,menu->fxvol,menu->speechvol);
    if (menu->levelpack == 9) {
      // need to adjust the values for the Pandora level pack,
      // otherwise it is too hard
      switch(menu->diff) {
    	case 0: game->difficulty=help->difficulty=menubg->difficulty=0.5; break;
    	case 1: game->difficulty=help->difficulty=menubg->difficulty=0.65; break;
    	case 2: game->difficulty=help->difficulty=menubg->difficulty=0.8; break;
    	case 3: game->difficulty=help->difficulty=menubg->difficulty=1.0; break;
    	case 4: game->difficulty=help->difficulty=menubg->difficulty=1.3; break;
    	case 5: game->difficulty=help->difficulty=menubg->difficulty=1.5; break;
    	case 6: game->difficulty=help->difficulty=menubg->difficulty=1.8; break;
      }
    } else {
      switch(menu->diff) {
    	case 0: game->difficulty=help->difficulty=menubg->difficulty=0.5; break;
    	case 1: game->difficulty=help->difficulty=menubg->difficulty=0.65; break;
    	case 2: game->difficulty=help->difficulty=menubg->difficulty=0.8; break;
    	case 3: game->difficulty=help->difficulty=menubg->difficulty=1.0; break;
    	case 4: game->difficulty=help->difficulty=menubg->difficulty=1.4; break;
    	case 5: game->difficulty=help->difficulty=menubg->difficulty=1.8; break;
    	case 6: game->difficulty=help->difficulty=menubg->difficulty=2.2; break;
      }
    }
    if (menu->levelpack != lvlpack) {
      printf("Changed level pack from %i to %i\n",menu->levelpack,lvlpack);
      lvlpack = menu->levelpack;
      menu->maxlvl = maxlvl[lvlpack];
      levelpackchanged=30;
      //menubg->loadlevel(menu->lpdir[lvlpack],0,NULL);
      //help->loadlevel(menu->lpdir[lvlpack],-1,NULL);
    }
    if (r == -100) return; // used just to init stuff
    if (r > 0 && !playing) {
      if (!menu->realtime) game->paused=true;
      else game->paused=false;
      showmenu = false;
      lvlnb=r;
      playing = true;
      menu->playing = true;
      game->gold = 0;
      loadlevel();
      if (menu->design && lvlpack != SELF_MADE) menu->level=1;
    }
    if (menu->design_options) {
	if (game->level->rows != menu->rows ||
	    game->level->cols != menu->cols) {
          game->level->rows = menu->rows;
          game->level->cols = menu->cols;
          game->level->initsize();
          game->level->initpaths(game->tl);
	}
	game->level->numwaves = menu->numwaves;
	game->level->initp = menu->initp;
	game->level->initgold = menu->initgold;
        game->clipsel();
	strcpy(game->level->title,menu->leveltitle);
    }
    if (playing) {
      if (menu->design && r<-200) {
        game->level->saveLevel(menu->lpdir[SELF_MADE],r+500);
        menu->draw_preview(text);
//        r = 1;
      }
      switch(r) {
        case 1: if (showmenu && !menu->design) if (sound) sound->playmusic(game->level->bgmusic);
        	showmenu=false; game->redraw_base=true;
        	break;
        case -2: playing=false; menu->playing=false; menu->level = lvlnb; break;
        case -3: showmenu=false; loadlevel(); break;
        case -10: game->eedit = !game->eedit; showmenu=false; game->clipsel(); break;
        case -11: game->redraw_base=true; break;
        default: break;
      }
    }
    if (r == -1) {showhelp = true; updatehelpshortcuts();}
    if (r == -4) {
	showstory = true;
	if (sound) sound->playmusic("data/music/story.ogg");
	story->pos = -1;
	story->offset = 0;
	// make sure the two buffers are identical
	menubg->draw_board(Screen,text);
	SDL_Flip(Screen);
	menubg->draw_board(Screen,text);
	SDL_Flip(Screen);
	menubg->draw_board(Screen,text);
	SDL_Flip(Screen);
    }
    if (r == -5) {
	credits = true;
	if (sound) sound->playmusic("data/music/credits.ogg");
	story->pos = -1;
	story->offset = 0;
    }
    if (r == -7) {
	showbriefing = true;
	showedbriefing=false;
	new_max_briefing();
	if (sound) sound->playmusic("data/music/briefing.ogg");
    }
    if (r == -17) {
	showmenu=true;
	menu->save_replay=true;
	menu->sel=1;
    }
    if (r == -15 || r == -18) {
	if (r == -15) replay->saveReplay(menu->replay_slot);
	menu->sel=0;
        if (startnext) {
                lvlnb++;
	        startnext=false;
	        showmenu=false;
	        loadlevel();
	}
    }
    if (r == -16) {
	save();
	replay->loadReplay(menu->replay_slot);
	if (replay->length > 0) {
	 playback=true;
	 showmenu=false;
	 playback_speed = 1;
	 game->initlevel(sound);
	 replay_pos = 0;
//         if (!game->realtime) game->paused=true;
//         else 
	 game->paused=false;
	}
    }
    
}


void do_key(SDLKey k, int onoff) {
	if (onoff && (k==8 || (k >= 32 && k < 127))
	    && ((menu->design_options && menu->sel==2 )
	              || (menu->hiscores && !menu->info ))) {
	    char *l;
	    if (menu->design_options)
		l = menu->leveltitle;
	    else {
		l = menu->myname;
		l[19]=0;
	    }
	    int rk;
	    if (SDL_GetModState() & KMOD_SHIFT) rk = k-32;
	    else rk = k;
//	    if (rk < 0) return;
	    for (int i=0; i<60; i++) {
		if (l[i] == 0) {
		    if (k == 8) {
			if (i>0) l[i-1] = 0;
		    } else if (i<59) {
			l[i] = rk;
			l[i+1] = 0;
		    }
		    break;
		}
	    }
	    menu->reset_texts();
	} else if (k >= K1_1 && k <= K1_9) {
	    if (onoff) { oldspeed = game->speed; game->speed = 1 + k-K1_1; }
	    else { game->speed = oldspeed; }
	    game->redraw_baseinfo=true;
	} else switch(k) {
	    case K1_RIGHT:
	    case K1_LEFT:
	    case K1_UP:
	    case K1_DOWN:
		if (onoff) arrowdown[k-K1_UP] = true;
		else {
		    arrowdown[k-K1_UP] = false; 
		    if (!arrowdown[0] && !arrowdown[1] && !arrowdown[2] && !arrowdown[3])
			arrowrepeat = 0;
		}
		if (onoff && arrowrepeat==0) arrowrepeat = 15;
	    case K1_HOME:
	    case K1_END:
	    case K1_PAGEUP:
	    case K1_PAGEDOWN:
	    case K1_RSHIFT:
	    case K1_RCTRL:
	    case K1_SPACE:
	    case K1_RETURN:
	    case K1_LALT:
	    case K1_0:
	    case K1_BACKSPACE:
	    case K1_p:
	    case K1_s:
	    case K1_LSHIFT:
	    case K1_COMMA:
	    case K1_PERIOD:
	    case K1_c:
	    case K1_h:
	    case K1_a: case K1_b: case K1_d: case K1_e: case K1_f: case K1_g:
	    case K1_i: case K1_j: case K1_k: case K1_l: case K1_m:
	    case K1_n: case K1_o: case K1_q: case K1_r: case K1_t: case K1_u:
	    case K1_v: case K1_w: case K1_x: case K1_y:
	    case K1_z:
		if (showmenu && !showhelp && !showstory && !credits && !showbriefing) {
		    //printf("Setting lvlpack=%i to %i\n",lvlpack,menu->levelpack);
		    lvlpack=menu->levelpack;
		    if (onoff && k != K1_RCTRL) menu_action(menu->move(k,sound));
		    else menu->tempscores=onoff;
		} else if(onoff) {
		  if (showhelp) {
		    //showhelp = false;
		    if (k == K1_HOME) {do_key(K1_LCTRL,1); return; }
		    help->move(k,sound);
		  } else if (showstory || credits) {
//		    story->pos++;
		    if (k==K1_HOME) {do_key(K1_LCTRL,1); return;}
		    Mix_FadeOutChannel(0,100);
		    story->pos += 2;
		    if (k==K1_UP && story->pos>0) story->pos -= 4;
		  } else if (showbriefing) {
		    if (k==K1_UP || k==K1_LEFT || k==K1_RSHIFT) story->briefing -= 1;
		    if (k==K1_DOWN || k==K1_RIGHT || k==K1_RCTRL) story->briefing += 1;
		    if (k==K1_HOME || k==K1_END) {
			if (story->newbriefings) story->briefing += 1;
			else { do_key(K1_LCTRL,1); return; }
		    }
		    if (story->briefing < 0) story->briefing = max_briefing;
		    if (story->briefing > max_briefing) story->briefing = 0;
		    showedbriefing=false;
		  } else {
		    game->move(k,sound);
		  }
		} else {
		  if (!showmenu && !showhelp && !showstory && !credits)
		    game->move_released(k,sound);
		}
		break;
//	    case K1_h:
	    case K1_F1:
		if (onoff) showhelp = !showhelp;
		if (showhelp) updatehelpshortcuts();
		game->redraw_base = true; // needed in case it is paused
		break;
/*	    case K1_z:
		if (onoff) make_screenshot=true;
		break;*/
/*	    case K1_x:
		if (onoff) make_video=!make_video;
		break;*/
	    case K1_LCTRL:
		if (onoff) {
		  arrowrepeat=0;
		  if (menu->save_replay) {
		    menu_action(-18);
		  } else if (menu->hiscores && !menu->info) {
		    do_key(K1_RETURN,onoff);
		  } else if (showhelp) {
		    showhelp=false;
		    menu->pos = 50;
		    menu->fadein = true;
		  } else if (showbriefing) {
		    showbriefing=false;
		    menu->pos = 50;
		    menu->fadein = true;
		    if (sound && !playing) sound->playmusic(MENUMUSIC);
		  } else if (!showmenu) {
		    showmenu = true;
		    if (playback) load();
		    playback = false;
		    menu->sel = 0;
		    menu->reset_texts();
		    if (!menu->design) {
		      menu->level = lvlnb;
		      menu->paths = game->show_paths;
		      if (sound) sound->playmusic(MENUMUSIC);
		      menu->pos = 50;
		      menu->fadein=true;
		      menu->options=false;
		    }
		  } else if (menu->options && !menu->soundoptions) {
		    menu->options=false;
		    menu->sel = 0;
		    menu->pos = 50;
		    menu->fadein = true;
		    menu->reset_texts();
		  } else if (playing && !menu->design_options && !menu->info) {
		    menu_action(1);
		  } else if (credits || showstory || (menu->design && !menu->design_options)) {
		    showstory=false;
		    credits=false;
		    menu->design = false;
		    menu->eedit = false;
		    menu->plevelpack = -1;
		    menu->pos = 50;
		    menu->fadein = true;
		    if (sound) sound->playmusic(MENUMUSIC);
		  } else if (menu->hiscores || menu->replays || menu->soundoptions || menu->info || menu->design_options) {
		    menu->hiscores = false;
		    menu->replays = false;
		    menu->design_options = false;
		    menu->soundoptions=menu->info=false;
		    menu->sel = 0;
		    menu->pos = 50;
		    menu->fadein = true;
		    menu->reset_texts();
		  }
		}
		break;
	    case K1_F12:
	    case K1_ESCAPE:
		if (onoff) {
		    if (!showmenu) do_key(K1_LCTRL,1);
		    else if (playback || credits || showstory || showbriefing || menu->options || menu->playing
			    || menu->hiscores || menu->design || menu->eedit
			    || menu->info || menu->replays || showhelp) {
		    if ((playing || credits || showstory || showbriefing || (menu->design && !menu->design_options))
		       && sound) sound->playmusic(MENUMUSIC);
		    playing=false; menu->playing=false; menu->level = lvlnb; 
		    showhelp = showstory = showbriefing = credits = false;
		    if (playback) load();
		    playback = false;
		    menu->options=false;
		    menu->design = false;
		    menu->design_options = false;
		    menu->eedit = false;
		    menu->hiscores = false;
		    menu->replays = false;
		    menu->soundoptions=false;
		    menu->info=false;
		    menu->plevelpack = -1;
		    menu->sel = 6;
		    menu->pos = 0;
		    menu->fadein = true;
		    menu->reset_texts();
		    } else throw Exiter("Pressed escape");
		}
		break;
	    default:
//		printf("Unknown key: %i\n",k);
		return;
	}
}
void do_click(int x, int y) {
	if (showhelp || showstory || credits || showbriefing) {
	    if (showhelp && (y<438 || x<676))
		help->do_click(x,y,sound);
	    else {
	        do_key(K1_ESCAPE,1);
	    }
	} else if (showmenu) {
		lvlpack=menu->levelpack;
		menu_action(menu->do_click(x,y,sound));
	} else {
		game->do_click(x,y,sound);
	}
}

// ---- web port: everything can be done by clicking ----
static UIButton skip_button() { return ui_button(700,438,792,472,K1_HOME,"Skip"); }

// Which key a click stands for (0: handle it as a click, as the original did).
// Clicks are turned into key presses so that they behave exactly like the keys,
// including how they are recorded in replays.
static int click_key(int x, int y) {
	if (showhelp) return 0;
	if (showstory || credits) return ui_hit(skip_button(),x,y) ? K1_HOME : K1_RIGHT;
	if (showbriefing) return story->briefing_key(x,y);
	if (showmenu) return 0;
	if (!game->level) return 0;
	return game->panel_key(x,y);
}
static int playback_click_key(int x, int y) {
	switch (game->panel_key(x,y)) {
	    case K1_LALT: return K1_p;        // pause/unpause the replay
	    case K1_LSHIFT: return K1_LSHIFT; // replay speed
	    case K1_LCTRL: case K1_F1: return K1_ESCAPE;
	    default: return 0;
	}
}

void do_translated_key(int v, SDLKey k, int onoff) {
    if (v<2) {
	if (k==K1_s) k = K1_LSHIFT;
	if (k==K1_p) k = K1_LALT;
	if (k==K1_c) k = K1_BACKSPACE;
	if (k==K1_h) k = K1_F1;
//	printf("translating (v%i) key k=%i\n",v,k);
    }
//    if (onoff) printf("replay key %i\n",k);

    // make sure that we never get stuck in pause
    if (k != K1_0 && k != K1_LALT) // && k != K1_F1 && k != K1_LCTRL)
	do_key(k,onoff);
//    else
//	printf("Unwanted key in replay: %i\n",k);
    game->paused=false;
}

bool check_hiscore() {
	if (scores) delete scores;
	scores = new Scores(menu->lpdir[lvlpack],lvlnb);
	Score s;
	s.difficulty = menu->diff;
	s.waves = game->currwave;
	s.won = !game->dead;
	s.used_nonrt = game->used_nonrt;
	s.energy = game->gold;
	s.lives = game->lives_left();
	if (scores->isHiScore(s)) {
	        menu->draw_msg(Screen,text,"New Highscore!");
	        if (sound) sound->speak("New highscore.");
		skipdelay(3000);
		strcpy(s.name,menu->myname);
		scores->addScore(s);
		scores->saveScores(menu->lpdir[lvlpack],lvlnb);
		showmenu=true;
		//menu->compute_total_stars();
		if (sound) sound->playmusic(MENUMUSIC);
		menu->pos = 0;
		menu->fadein=true;
		menu->options=false;
		menu->info=false;
		menu->hiscores=true;
		menu->reset_texts();
		menu->plevel=-1;
		menu->level=lvlnb;
		return true;
	}
	menu->save_replay=true;
	showmenu=true;
	if (sound) sound->playmusic(MENUMUSIC);
	menu->pos = 0;
	menu->sel = 1;
	menu->fadein=true;
	menu->options=false;
	menu->info=false;
//	return false;
    return true;
}

#define SCALE 32


void mainloop() {
  SDL_Event event;
  Uint32 ticks;
  int frames = 0;
  int totframes = 0;
  int realtotframes = 0;
  int repeatframes = 0;
  int d = 0;
//  int th = 0;
  int dropped = 0;
  bool dropnext = false;
  bool nodropnext = false;
//  Uint32 beginticks = SDL_GetTicks();
  Uint32 rbeginticks = SDL_GetTicks();
  while(1) {
//    printf("Mainloop at %i ticks\n",ticks);
    bool playing_game = (!showmenu && !showhelp && !credits && !showstory && !playback && !showbriefing);
#ifdef __EMSCRIPTEN__
    // web port: pause the game when the page goes to the background (other tab, phone home screen)
    if (playing_game && game->realtime && !game->paused && !game->design && !game->eedit
        && game->level && game->level->loaded && web_page_hidden()) {
      game->paused = true;
      game->redraw_base = true;
    }
#endif
    if (playback) {
//        if (showhelp) throw Exiter("help during replay?");
	while (replay_pos < replay->re.size()
	  && game->clock >= replay->re[replay_pos].frame) {
	    int x = replay->re[replay_pos].x;
	    int y = replay->re[replay_pos].y;
	    switch (replay->re[replay_pos].type) {
		case 0: do_translated_key(replay->format_version,(SDLKey)x,y); break;
		case 1: do_click(x,y); break;
		case 2: game->sel_offset(x,y); break;
		case 3: game->tower_offset(x,y); break;
		case 4: if (x==0)  game->realtime = y;
			else game->position_after_build = y;
			break;
		default: break;
	    }
	    replay_pos++;
	}
	while(SDL_PollEvent(&event)) {
	    int pk = 0;
	    if (event.type == SDL_KEYDOWN) pk = event.key.keysym.sym;
	    else if (event.type == SDL_MOUSEBUTTONDOWN) pk = playback_click_key(event.button.x,event.button.y);
	    if (pk) {
		switch(pk) {
		    case K1_LSHIFT: playback_speed = (playback_speed==0 || playback_speed>=16) ? 1 : playback_speed*2; break;
		    case K1_RIGHT: playback_speed *= 2; if (playback_speed==0) playback_speed=1; break;
		    case K1_LEFT: playback_speed /= 2; break;
		    case K1_LALT:
		    case K1_0:
		    case K1_p: if (playback_speed) playback_speed=0; else playback_speed=1; break;
		    case K1_SPACE: do_key(K1_SPACE,1); break;
/*	    case K1_x:
		make_video=!make_video;
		break;*/
		    case K1_HOME:
		    case K1_LCTRL:
		    case K1_ESCAPE:
			do_key(K1_ESCAPE,1);
			arrowrepeat=0;
			playback = false;
			showmenu = true;
			playback_speed=1;
			// avoid repeat-key trouble
			do_key(K1_UP,0); do_key(K1_DOWN,0); do_key(K1_LEFT,0); do_key(K1_RIGHT,0); 
			//if (sound) sound->playmusic(MENUMUSIC);
			break;
		    default: break;
		}
		nodropnext = true;
		dropnext = false;
	    }
	}
	clip(playback_speed,0,256);
    } else {
      while(SDL_PollEvent(&event)) {
	switch (event.type) {
		case SDL_KEYDOWN:
			playing_game = (!showmenu && !showhelp && !credits && !showstory && !playback && !showbriefing);
			if (game->paused && game->realtime) playing_game = false;
			do_key(event.key.keysym.sym,1);
			if (playing_game ) {
			 if (game->paused && game->realtime) playing_game = false;
			 playing_game = (!showmenu && !showhelp && !credits && !showstory && !playback && !showbriefing);
			 int ks = event.key.keysym.sym;
			 bool meta = (ks == K1_LCTRL || ks == K1_ESCAPE || ks == K1_F12 || ks == K1_F1);
			 if (playing_game && !meta) replay->event(game->clock,0,ks,1);
			}
			break;
		case SDL_KEYUP:
			do_key(event.key.keysym.sym,0);
			// no recording of keyup events except for 1-9 and B
			if (playing_game && 
			((event.key.keysym.sym >= K1_1 && event.key.keysym.sym <= K1_9)
			 || event.key.keysym.sym == K1_END)
//			 || (event.key.keysym.sym >= K1_UP && event.key.keysym.sym <= K1_LEFT))
			) replay->event(game->clock,0,event.key.keysym.sym,0);
			break;
		case SDL_MOUSEBUTTONDOWN: {
			int vk = click_key(event.button.x,event.button.y);
			if (event.button.button == SDL_BUTTON_RIGHT) vk = K1_HOME;  // right click: cancel
			if (vk) {
			    web_key(vk,1);
			    web_key(vk,0);
			    break;
			}
			do_click(event.button.x,event.button.y);
			if (playing_game) replay->event(game->clock,1,event.button.x,event.button.y);
			break;
		}
//		case SDL_JOYAXISMOTION:
//			do_nub(event.jaxis.which);
//			break;
		case SDL_QUIT:
			throw Exiter("Close button of window clicked");
	}
//	th = 0;
	dropnext = false;
	frames = 0;
	d = 0;
	showedbriefing = false;
      }
      {
        int mx, my;
        if (compat_mouse_moved(&mx,&my) && showmenu && !showhelp && !credits && !showstory && !showbriefing)
          menu->hover(mx,my);
      }
      if (arrowrepeat && (!playback || replay->format_version < 2)) {
        if (arrowrepeat>1) {arrowrepeat--; repeatframes=-1; }
        else {
	    bool nonedown=true;
            for (int i=0; i<4; i++) {
              if (arrowdown[i]) {
                if (repeatframes % 4 == 0) {
            	    do_key((SDLKey) (i+K1_UP),1);
            	    if (!playback && playing_game) replay->event(game->clock,0,(i+K1_UP),1);
            	}
                nonedown=false;
              }
            }
            if (nonedown) arrowrepeat=0;
        }
      }
      int x=SDL_JoystickGetAxis(nub1,0)/SCALE;
      int y=SDL_JoystickGetAxis(nub1,1)/SCALE;
      if (!showhelp && !showmenu && game->level && (x || y)) {
	game->tower_offset(x,y);
	replay->event(game->clock,3,x,y);
      }
      x=SDL_JoystickGetAxis(nub0,0)/SCALE;
      y=SDL_JoystickGetAxis(nub0,1)/SCALE;
      if (!showhelp && !showmenu && game->level && (x || y)) {
	game->sel_offset(x,y);
	replay->event(game->clock,2,x,y);
      } else if (showhelp && (x || y)) help->sel_offset(x,y);
    }
    
    ticks = SDL_GetTicks();
    if (levelpackchanged>0) {
	//printf("change: %i\n",levelpackchanged);
	levelpackchanged--;
	if (levelpackchanged==10) {
	    menubg->loadlevel(menu->lpdir[lvlpack],0,NULL);
	    help->loadlevel(menu->lpdir[lvlpack],-1,NULL);
	    frames = 0;
	}
	if (levelpackchanged>10) fade += 13;
    }
    if (fade>255) fade=255;
    if (levelpackchanged<10 && fade>0) fade -= 10;
    if (fade<0) fade = 0;

    if (showhelp) {
//	if (playback) {
//	    printf("game clock: %i\n",game->clock);
//	}
	help->do_step(NULL);
	help->draw_board(Screen,text);
    } else if (credits) {
	if (!story->draw_credits(Screen,text,sound)) {
	    ui_draw_button(Screen,text,skip_button());
	} else {
	    credits=false;
	    if (sound) sound->playmusic(MENUMUSIC);
	    menu->pos=0;
	    menu->fadein=true;
	    frames=0;
	}
    } else if (showbriefing) {
	if (!showedbriefing) {
	    if (story->draw_briefing(Screen,text,sound,help))
		showedbriefing=true;
	} else {
	    dropnext=true;
	}
    } else if (showstory) {
	SDL_Rect re;
	help->clock++;
	Enemy se;
	for (int ppos=-3; ppos<3; ppos++) {
	  se = help->enemy[(1+story->pos-ppos)%help->enemy.size()];
	  for (int i=0; i<9; i++) {
	    se.dr = (i<2||i>6 ? 1 : 2);
	    se.dc = (i/3)-1;
	    re.y=250+2*story->offset-abs(4-i)*30+ppos*2*70;
	    re.w=re.h=64-abs(4-i)*10;
	    re.x=40+90*i-(4-i)*(ppos*70+story->offset)/4-re.w/2;
	    help->draw_enemy(&re,Screen,se);
	  }
	}
	if (!story->draw_story(Screen,text,sound)) {
	    ui_draw_button(Screen,text,skip_button());
	} else {
	    showstory=false;
	    if (sound) sound->playmusic(MENUMUSIC);
	    menu->pos=0;
	    menu->fadein=true;
	    frames=0;
	}// else SDL_Delay(20); // make sure espeak gets enough time
	
    } else if (showmenu) {
	//printf("Computing menu frame %i\n",frames);
	if (menu->menubg && !menu->hiscores && menubg->do_step(NULL))
	  for (int i=0; i<menubg->level->nb_dests; i++)
	    if (menubg->level->m(menubg->level->destr[i],menubg->level->destc[i]).hp<1)
	      menubg->level->m(menubg->level->destr[i],menubg->level->destc[i]).hp=10;
	  //loadlevel(lvlpack,0,NULL);
	if (!dropnext) {
	//printf("Drawing menu bg\n");
	    if (menu->design)
	      game->draw_board(Screen,text);
	    else if (menu->menubg && !menu->hiscores) {
	      menubg->draw_board(Screen,text);
	    } else {
	      SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,80,80,80));
	    }
	    if (fade>0) boxRGBA(Screen,0,0,800,480,0,0,0,fade);

	//printf("Drawing menu\n");
	    menu->draw_menu(Screen,text,sound);
	//printf("Drawing menu: done\n");
//	    if (frames%21==0) SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,rand()%256,rand()%256,250));
//	    boxRGBA(Screen,0,0,799,479,0,0,0,20);
//	    SDL_Flip(Screen);
	} else {
	    menu->pos++;
	}

    } else if (!game->level || !game->level->loaded) {
      // web port: never run or draw a game without a level (this crashed after skipping the story)
      printf("No level loaded: back to the menu\n");
      showmenu = true;
      playback = false;
      menu->pos = 50;
      menu->fadein = true;
    } else {
      int done = (playback && playback_speed==0 ? false : game->do_step(sound));
      if (!nodropnext && playback && (playback_speed==0 || totframes % playback_speed > 0)) dropnext = true;
      if (make_video || !dropnext) {
          nodropnext = false;
          game->draw_board(Screen,text);
          if (playback && !make_video) {
            boxRGBA(Screen,0,0,800,15,80,80,80,100);
            boxRGBA(Screen,100,0,700,12,0,0,0,120);
            int barw = 596*game->clock / replay->length;
            boxRGBA(Screen,102,0,102+barw,10,255,180,0,180);
            char msg[20];
            snprintf(msg,20,"%02i:%02i:%02i",game->clock/FPS / 60,game->clock/FPS % 60, (game->clock % FPS)*100/FPS);
            text->drawtext_cc(msg, Screen, 50, 6, white, text->tiny);
            if (playback_speed>1) {
              snprintf(msg,20,"%ix",playback_speed);
              text->drawtext_cc(msg, Screen, 750, 6, white, text->tiny);
            } else if (playback_speed == 0) {
              snprintf(msg,20,"Paused");
              text->drawtext_cc(msg, Screen, 750, 6, white, text->tiny);
            }
          }
          if (game->paused && game->realtime) dropnext=true; // no redraws while paused
      }
      if (done && playback) {
        playback = false;
        showmenu = true;
        // avoid repeat-key trouble
	do_key(K1_UP,0); do_key(K1_DOWN,0); do_key(K1_LEFT,0); do_key(K1_RIGHT,0); 
	arrowrepeat=0;
	if (sound) sound->playmusic(MENUMUSIC);
        playback_speed = 1;
      } else if (done && !playback) {
        frames = 0;
	if (done == 1) {
	    if (sound) sound->stoploopsound(-1);
	    Mix_FadeOutMusic(200);
	    if (sound) sound->playsound(8,127);
	    menu->draw_msg(Screen,text,"Level Completed!");
	    while (SDL_PollEvent(&event)) {} // clear buffers
	    if (sound) sound->speak("Level completed.");
	    skipdelay(3000);
	    if (!check_hiscore()) {
	      lvlnb++;
	      loadlevel();
	    }
	    startnext=true;
	}
	else {
	    if (sound) sound->stoploopsound(-1);
	    Mix_FadeOutMusic(200);
	    if (sound) sound->playsound(9,127);
	    menu->draw_msg(Screen,text,"Game Over!");
	    while (SDL_PollEvent(&event)) {} // clear buffers
	    if (sound) sound->speak("Game over.");
	    skipdelay(3000);
	    if (!check_hiscore()) {
	      if (sound) sound->playmusic(MENUMUSIC);
	    }
	
	    showmenu = true;
	    playing = false;
	    menu->playing = false;
	    menu->level = lvlnb;
	
	}
      }
    }

    if (make_screenshot) {
	char sfn[80];
	snprintf(sfn,80,"microbes_screenshot_%02i.bmp",screenshotnb);
	SDL_SaveBMP(Screen,sfn);
	screenshotnb++;
	make_screenshot=false;
    }
    if (make_video) {
	char sfn[200];
//	snprintf(sfn,200,"/tmp/microbes_frame_%05i.bmp",realtotframes);
	snprintf(sfn,200,"video_out/microbes_frame_%05i.bmp",realtotframes);
	SDL_SaveBMP(Screen,sfn);
//	snprintf(sfn,200,"convert /tmp/microbes_frame_%05i.bmp video_out/microbes_frame_%05i.png",realtotframes,realtotframes);
//	system(sfn);
//	snprintf(sfn,200,"rm /tmp/microbes_frame_%05i.bmp",realtotframes);
//	system(sfn);
    }
    if (!dropnext || make_video) SDL_Flip(Screen);
    if (playback_speed == 0) d = delay;
    else d = delay/playback_speed - (SDL_GetTicks()-ticks) + (d<0 ? d : 0);
    if (dropnext) dropnext=false;  // don't drop two frames in a row
    else if (d < -delay && frames>3 && !showstory) {dropnext=true; dropped++;}


    if (frames==3 && d<0) d=0; // warm up gracefully, ignore first few frames
    frames++;
    totframes++;
    realtotframes++;
    repeatframes++;
    ticks = SDL_GetTicks();
    if (totframes%1000==0 && totframes>0) {
      if (ticks-rbeginticks > 0) printf("frames:%i in %u ms (%.2f/%i FPS), menubg: %i enemies / game: %i enemies\n",totframes,ticks-rbeginticks,1000.0*totframes/(ticks-rbeginticks),FPS,menubg->enemy.size(),game->enemy.size());
      if (dropped) printf("dropped %i/%i frames (%.2f%%)\n",dropped,totframes,dropped*100.0/totframes);
    }
    if (totframes%1000==0) {rbeginticks = ticks; totframes=0; dropped=0;}

//    printf("%i/%i\n",d,delay);
    if (d>0) SDL_Delay(d);
//    else SDL_Delay(10); // to help the audio to keep up and not hog the CPU
  }
}


#ifdef __EMSCRIPTEN__
static const bool kUseExceptionHandler = false;
static void backtrace_symbols_fd(void **, size_t, int) {}
static size_t backtrace(void **, size_t) { return 0; }

// The Pandora 'run' script copied the bundled levels to a writable place.
// Here: /app/save is persistent (IndexedDB), /app/levels and /app/replays point into it.
static void copy_file(const char *from, const char *to) {
	FILE *in = fopen(from, "rb"); if (!in) return;
	FILE *out = fopen(to, "wb"); if (!out) { fclose(in); return; }
	char buf[4096]; size_t n;
	while ((n = fread(buf, 1, sizeof buf, in)) > 0) fwrite(buf, 1, n, out);
	fclose(in); fclose(out);
}
#include <dirent.h>
static void copy_dir(const char *from, const char *to, bool overwrite) {
	mkdir(to, 0777);
	DIR *d = opendir(from); if (!d) return;
	struct dirent *e;
	while ((e = readdir(d))) {
		if (e->d_name[0] == '.') continue;
		char f[512], t[512]; struct stat st;
		snprintf(f, sizeof f, "%s/%s", from, e->d_name);
		snprintf(t, sizeof t, "%s/%s", to, e->d_name);
		stat(f, &st);
		if (S_ISDIR(st.st_mode)) copy_dir(f, t, overwrite);
		else if (overwrite || access(t, F_OK) != 0) copy_file(f, t);
	}
	closedir(d);
}
static void web_setup_files() {
	chdir("/app");
	web_init_filesystem();
	int version = 0;
	FILE *fp = fopen("save/levels/version", "r");
	if (fp) { if (fscanf(fp, "%d", &version) != 1) version = 0; fclose(fp); }
	// copy bundled levels, but never overwrite scores or self-made levels
	copy_dir("levels_a", "save/levels", false);
	if (version < 107) copy_file("levels_a/version", "save/levels/version");
	mkdir("save/replays", 0777);
	symlink("/app/save/levels", "/app/levels");
	symlink("/app/save/replays", "/app/replays");
}
#else
static const bool kUseExceptionHandler = true;
#endif

// thanks to Stevem Craft for this snippet
void handler(int sig) {
    void *array[ 16 ];
    size_t size;
    // get void*'s for all entries on the stack
    size = backtrace(array, sizeof( array ) );
    // print out all the frames to stderr
    fprintf(stderr, "Error: signal %d:\n", sig);
    backtrace_symbols_fd( array, size, 2 );
    SDL_Quit();
    exit( 1 );
}


int main(int argc, char **argv) {

	const bool Fullscreen = true;
	if ( kUseExceptionHandler ) {
		signal(SIGSEGV, handler);
		signal(SIGBUS, handler);
	}

	// cause a segfault for testing
	//int *i; i = 0; *i = 5;

#ifdef __EMSCRIPTEN__
	web_setup_files();
#endif
	printf("Initializing SDL...\n");
	if ( SDL_Init(SDL_INIT_VIDEO) < 0 )
	{
		fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
		return 1;
	}

	try {
		printf("OK.\n");
		
		SDL_WM_SetCaption("Pandora Microbes!", NULL);

		printf("Setting video mode: 800x480x32...");
		Uint32 flags = SDL_HWSURFACE | SDL_DOUBLEBUF;
		if (Fullscreen)
			flags |= SDL_FULLSCREEN;
		Screen = SDL_SetVideoMode(800, 480, 32, flags);
		if ( Screen == NULL )
			throw Exiter(SDL_GetError());
		else
			printf("OK\n");

		/*
		const SDL_Color white = {255,255,255};
		SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		text->drawtext_cc("Loading...",Screen,400,240,white,text->huge);
		text->drawtext_cc("Audio initialization",Screen,400,300,white,text->big);
		SDL_Flip(Screen);
		*/
		if ( SDL_Init(SDL_INIT_AUDIO) < 0 ) {
		  fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
		  throw Exiter("Audio init problem");
		} else printf("Audio initialized.\n");
		
		sound = new Sound();
		if (sound->opened==false) {
		    delete sound;
		    sound = NULL;
		}
		if (sound) sound->playmusic("data/music/intro.ogg",0);
		printf("Music OK.\n");
		
		IMG_Init(IMG_INIT_PNG);
		SDL_Surface *loading=IMG_Load("data/wb_intro.png");
		//SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		SDL_BlitSurface(loading,NULL,Screen,NULL);
		SDL_Flip(Screen);
		
		printf("Splash screen OK.\n");
		menu = new Menu();
		printf("Menu loaded.\n");
		
		//if (sawstory && sound) sound->playmusic("data/music/intro.ogg",1000);
		/*
		SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		text->drawtext_cc("Loading...",Screen,400,240,white,text->huge);
		text->drawtext_cc("Menu and settings",Screen,400,300,white,text->big);
		SDL_Flip(Screen);
		*/

		text = new Text();
		printf("Text initialized.\n");

		SDL_Surface *icon=IMG_Load("icon.png");
		SDL_WM_SetIcon(icon, NULL);

#ifndef __EMSCRIPTEN__
		printf("Initializing nubs...\n");
		SDL_InitSubSystem(SDL_INIT_JOYSTICK);
		int numjs=SDL_NumJoysticks();
//		printf("num: %i\n",numjs);
		SDL_Joystick *js;
		for(int i=0; i<numjs; i++) {
		  js = SDL_JoystickOpen(i);
		  if (js) {
		    printf("Found joystick %s\n", SDL_JoystickName(i));
//		    printf("  axes: %d\n", SDL_JoystickNumAxes(js));
		    if(!strcmp(SDL_JoystickName(i),"nub0")) {
			nub0 = js;
			nub0idx = i;
			printf("   found left nub!\n");
		    } else if(!strcmp(SDL_JoystickName(i),"nub1")) {
			nub1 = js;
			nub1idx = i;
			printf("   found right nub!\n");
		    } else SDL_JoystickClose(js);
		    
		  } else printf("oops\n");
		}

#endif
#ifndef __EMSCRIPTEN__
		SDL_ShowCursor(SDL_DISABLE);  // Pandora: touchscreen, no pointer
#endif




		/*
		SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		text->drawtext_cc("Loading...",Screen,400,240,white,text->huge);
		text->drawtext_cc("Game initialization",Screen,400,300,white,text->big);
		SDL_Flip(Screen);
		*/

		srand(time(NULL));
		game = new Game();
		help = new Game();
		story = new Story();
		load();
		menubg = new Game();

		replay = new Replay(game);

		/*
		SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		text->drawtext_cc("Loading...",Screen,400,240,white,text->huge);
		text->drawtext_cc("Help screen",Screen,400,300,white,text->big);
		SDL_Flip(Screen);
		*/


		help->loadlevel(menu->lpdir[lvlpack],-1,NULL);

		/*
		SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		text->drawtext_cc("Loading...",Screen,400,240,white,text->huge);
		text->drawtext_cc("Menu background",Screen,400,300,white,text->big);
		SDL_Flip(Screen);
		*/

		printf("Loading menu bg\n");
		if (menubg->loadlevel(menu->lpdir[lvlpack],0,NULL))
		   printf("Loading menu bg OK\n");
		else
		   printf("Loading menu bg not OK\n");
		showhelp = false;
		showmenu = true;

//		showmenu = false;
//		game->loadlevel(0,1,sound);

		printf("Init menu\n");
		menu_action(-100);
		printf("Loading done\n");

		bool skipintro=false;
		SDL_Event e;
		while (SDL_PollEvent(&e)) {}

		int k=0;
		while (!skipintro && sound && k++<5) {
		    if (SDL_PollEvent(&e)) {
			skipintro=true;
			break;
		    } else SDL_Delay(100);
		}

		if (sound) sound->speak("Wildebeest Productions","en-us+credits -s140",80);

		while (!skipintro && sound && sound->speaking()) {
		    if (SDL_PollEvent(&e)) {
			skipintro=true;
			break;
		    } else SDL_Delay(100);
		}


		if (sound && !sound->speaking()) sound->speak("presents:","en-us+credits -s140",60);
		for (int i=10; i<255; i+=10) {
		    SDL_BlitSurface(loading,NULL,Screen,NULL);
		    boxRGBA(Screen,0,0,799,479,0,0,0,i);
		    SDL_Flip(Screen);
		    SDL_Delay(20);
		}
		SDL_FreeSurface(loading);
		SDL_Rect lpos;
		if (!skipintro) {
		loading=IMG_Load("data/dragonboxlogo.png");

		while (!skipintro && sound && sound->speaking()) {
		    if (SDL_PollEvent(&e)) {
			skipintro=true;
			break;
		    } else SDL_Delay(100);
		}

		lpos.x=0; //200;
		lpos.y=0; //50;
		//SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		//SDL_BlitSurface(loading,NULL,Screen,&lpos);
		//SDL_Flip(Screen);
		if (sound) sound->speak("Second place in the DragonBox coding competition","en-us+compo -s200",230);
		for (int i=240; i>=0; i-=10) {
		    SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		    SDL_BlitSurface(loading,NULL,Screen,&lpos);
		    boxRGBA(Screen,0,0,799,479,0,0,0,i);
		    SDL_Flip(Screen);
		    SDL_Delay(10);
		}
		while (!skipintro && sound && sound->speaking()) {
		    if (SDL_PollEvent(&e)) {
			skipintro=true;
			break;
		    } else SDL_Delay(100);
		}
		for (int i=10; i<255; i+=10) {
		    SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		    SDL_BlitSurface(loading,NULL,Screen,&lpos);
		    boxRGBA(Screen,0,0,799,479,0,0,0,i);
		    SDL_Flip(Screen);
		    SDL_Delay(30);
		}
		SDL_FreeSurface(loading);
		}
		SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		SDL_Flip(Screen);
		
		menu->pos=0;
		menu->fadein=true;

		loading=IMG_Load("data/title.png");
		IMG_Quit();
		story->title = SDL_DisplayFormat(loading);
		SDL_FreeSurface(loading);

		if (!skipintro) {
		lpos.x=200;
		lpos.y=50;
		int oposx=123;
		int oposy=321;
		int WIGGLE_X=300;

		for (int i=-700; i<=255; i+=5) {
		    lpos.x = 200+WIGGLE_X*sin(oposx*M_PI/10);
		    lpos.y = 80+WIGGLE_X*sin(oposy*M_PI/8);
		    if (WIGGLE_X>0) WIGGLE_X -= 1+WIGGLE_X/20;
		    oposx++;
		    oposy++;
		    SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		    SDL_BlitSurface(story->title,NULL,Screen,&lpos);
		    if (i>0) boxRGBA(Screen,0,0,799,479,0,0,0,i);
		    SDL_Flip(Screen);
		    if (sound && i==-650) sound->speak("Pandora Microbes " VERSIONSTR,"en-us+credits -s160");
		    if (i>-400 && i<-350) WIGGLE_X += 10;
		    SDL_Delay(20);
		    if (SDL_PollEvent(&e)) {
			skipintro=true;
			break;
		    }
		    if (i==0) {
			// render first menu frame to get everything initialized
			menubg->draw_board(Screen,text);
			menu->draw_menu(Screen,text,sound);
		    }
		}
		}

		// cause a segfault for testing
		//int *i; i = 0; *i = 5;

		if (sawstory && sound) sound->playmusic(MENUMUSIC,8000);
		if (!sawstory) {
		  while (!skipintro && sound && sound->speaking()) {
		    if (SDL_PollEvent(&e)) {
			skipintro=true;
			break;
		    } else SDL_Delay(100);
		  }
		}
		if (!sawstory) {
//		   SDL_Delay(100);
//		   printf("Intro message\n");
//		   sound->speak("Pandora Microbes 1.0");
//		} else {
		   SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		   SDL_Flip(Screen);
		   SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		   SDL_Flip(Screen);
		   SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		   SDL_Flip(Screen);
		   showstory=true;
		   if (sound) sound->playmusic("data/music/story.ogg");
		}
		sawstory=true;

		/*
		SDL_FillRect(Screen,NULL,SDL_MapRGB(Screen->format,0,0,0));
		text->drawtext_cc("Loading...",Screen,400,240,white,text->huge);
		text->drawtext_cc("Done!",Screen,400,300,white,text->big);
		SDL_Flip(Screen);
		*/
		
		printf("Initialization complete\n");
		while (SDL_PollEvent(&e)) {}


		mainloop();
	}
	catch(Exiter &e)
	{
		printf("\nExiting: %s\n", e.message.c_str());
	}
	if (sound) sound->exit();
/*
	printf("Rmask=%i \n",Screen->format->Rmask);
	printf("Gmask=%i \n",Screen->format->Gmask);
	printf("Bmask=%i \n",Screen->format->Bmask);
	printf("Amask=%i \n",Screen->format->Amask);
	printf("Rshift=%i \n",Screen->format->Rshift);
	printf("Gmask=%i \n",Screen->format->Gshift);
	printf("Bmask=%i \n",Screen->format->Bshift);
	printf("Amask=%i \n",Screen->format->Ashift);

	printf("Rmask=%i \n",game->base->format->Rmask);
	printf("Gmask=%i \n",game->base->format->Gmask);
	printf("Bmask=%i \n",game->base->format->Bmask);
	printf("Amask=%i \n",game->base->format->Amask);
	printf("Rshift=%i \n",game->base->format->Rshift);
	printf("Gmask=%i \n",game->base->format->Gshift);
	printf("Bmask=%i \n",game->base->format->Bshift);
	printf("Amask=%i \n",game->base->format->Ashift);
	*/
	save();
#ifdef __EMSCRIPTEN__
	web_sync_filesystem();
	web_game_exited();
#endif
	SDL_Quit();
	
	if (text) delete text;
	if (game) delete game;
	if (story) delete story;
	if (help) delete help;
	if (menubg) delete menubg;
	if (menu) delete menu;
	if (sound) delete sound;
	
	return 0;
}

