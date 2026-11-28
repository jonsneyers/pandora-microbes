#include "menu.h"
#include "hiscores.h"

static const SDL_Color white = {255,255,255};
static const SDL_Color selectedcolor = {255,255,150};
static const SDL_Color gold = {255,215,0};
static const SDL_Color grey = {180,180,180};
static const SDL_Color silver = {200,200,210};
static const SDL_Color black = {100,100,100};
static const char onoff[2][4] = {"off","on"};
static const char details[4][10] = {"minimal", "less", "normal", "full"};



#define PREVIEW_BORDER ((i==2?18:12))

// counting from 0
int Menu::nbopts() {
    if (hiscores && !info) return 1;
    if (replays) return 1;
    if (save_replay) return 1;
    if (options) {
	if (soundoptions) return 3;
	else return 7;
    } else {
	if (info) {
	    if (hiscores) return 1;
	    else return 5;
	} else if (playing) {
	    if (design_options) return 5;
	    return 4;
	}
	else return 6;
    }
}

const int rounded_edge[4] = {4,2,1,1};
inline void Menu::draw_rounded_thing(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text, int ttl, int ttr, int tbl, int tbr, int i) {
  if (re->x < -GRIDP) return;
  if (re->y < -GRIDP) return;


  bool topcurves=true;
  bool bottomcurves=true;
  if (ttl==t.type && ttr==t.type) topcurves=false;
  if (tbl==t.type && tbr==t.type) bottomcurves=false;
  if (!topcurves && !bottomcurves) {draw_thing(re,surface,t,text,i); return;}
  SDL_Rect tre;
  if (t.type < 32 || t.type > 127) return; // should not happen
  tre.x = GRIDP*(t.type % 8);
  tre.y = GRIDP*(t.type/8 - 4);
  tre.w = GRIDP;
  tre.h = 1;
  SDL_Rect sre = *re;
//  SDL_BlitSurface(tiles,&tre,surface,re);
  if (topcurves) {
   for (int y=0; y<4; y++) {
    if (ttl != ' ') {
     tre.x = GRIDP*(ttl % 8);
     tre.y = GRIDP*(ttl/8 - 4) + y;
     tre.w = rounded_edge[y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x + rounded_edge[y];
    if (t.type != ' ') {
     tre.x = GRIDP*(t.type % 8) + rounded_edge[y];
     tre.y = GRIDP*(t.type/8 - 4) + y;
     tre.w = GRIDP - 2*rounded_edge[y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x + GRIDP - rounded_edge[y];
    if (ttr != ' ') {
     tre.x = GRIDP*(ttr % 8) + GRIDP - rounded_edge[y];
     tre.y = GRIDP*(ttr/8 - 4) + y;
     tre.w = rounded_edge[y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x;
    sre.y++;
   }
   tre.x = GRIDP*(t.type % 8);
   tre.y = GRIDP*(t.type/8 - 4)+4;
   tre.w = GRIDP;
   tre.h = 4;
   SDL_BlitSurface(tiles,&tre,surface,&sre);
  } else if (t.type != ' ') {
   tre.x = GRIDP*(t.type % 8);
   tre.y = GRIDP*(t.type/8 - 4);
   tre.w = GRIDP;
   tre.h = 8;
   SDL_BlitSurface(tiles,&tre,surface,&sre);
  }
  sre.x = re->x;
  sre.y = re->y + 8;
  if (bottomcurves) {
   tre.h = 1;
   for (int y=8; y<12; y++) {
    if (tbl != ' ') {
     tre.x = GRIDP*(tbl % 8);
     tre.y = GRIDP*(tbl/8 - 4) + y;
     tre.w = rounded_edge[11-y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x + rounded_edge[11-y];
    if (t.type != ' ') {
     tre.x = GRIDP*(t.type % 8) + rounded_edge[11-y];
     tre.y = GRIDP*(t.type/8 - 4) + y;
     tre.w = GRIDP - 2*rounded_edge[11-y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x + GRIDP - rounded_edge[11-y];
    if (tbr != ' ') {
     tre.x = GRIDP*(tbr % 8) + GRIDP - rounded_edge[11-y];
     tre.y = GRIDP*(tbr/8 - 4) + y;
     tre.w = rounded_edge[11-y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x;
    sre.y++;
   }
  } else if (t.type != ' ') {
   tre.x = GRIDP*(t.type % 8);
   tre.y = GRIDP*(t.type/8 - 4)+8;
   tre.w = GRIDP;
   tre.h = 4;
   SDL_BlitSurface(tiles,&tre,surface,&sre);
  }
  if (t.type == '*') {
        char msg[8];
        snprintf(msg,8,"%i",llevel[i]->initp);
        text->drawtext_cc(msg,surface,re->x+GRIDP/2,re->y+GRIDP/2,white,text->tiny);
  }
}
void Menu::draw_thing(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text, int i) {
  SDL_Rect tre;
  if (t.type < 32 || t.type > 127) return; // should not happen
  tre.x = GRIDP*(t.type % 8);
  tre.y = GRIDP*(t.type/8 - 4);
  tre.w = tre.h = GRIDP;
  if (SDL_BlitSurface(tiles,&tre,surface,re)) throw Exiter("meh");
  if (t.type == '*') {
        char msg[8];
        snprintf(msg,8,"%i",llevel[i]->initp);
        text->drawtext_cc(msg,surface,re->x+GRIDP/2,re->y+GRIDP/2,white,text->tiny);
  }
}
void Menu::draw_preview(Text *text) {
  for (int i=0; i<5; i++) {
//    printf("Loading preview %i (level %i)\n",i, level+i-1);
    if (level+i-2 <= 0 || level+i-2>100) {
	SDL_FillRect(preview[i],NULL,SDL_MapRGBA(preview[i]->format,250,0,250,0));
	continue;
    }
    if (llevel) delete llevel[i];
    llevel[i] = new Level(lpdir[(design?SELF_MADE:levelpack)], level+i-2, false);
    if (!llevel[i]->loaded && llevel[i]->nb_dests && (design?SELF_MADE:levelpack)==SELF_MADE) {
	SDL_FillRect(preview[i],NULL,SDL_MapRGBA(preview[i]->format,250,250,250,150-abs(i-2)*40));
        text->drawtext_cc("Free slot",preview[i],75,50,black,text->small);
        strcpy(llevel[i]->title, "Empty level slot");
        continue;
	//throw Exiter("Could not load preview");
    } else if (!llevel[i]->loaded && !design && levelpack!=SELF_MADE) {
	SDL_FillRect(preview[i],NULL,SDL_MapRGBA(preview[i]->format,250,0,250,0));
        strcpy(llevel[i]->title, "No level");
	continue;
    }

    if (tl) {
      if (strcmp(tl->myname,llevel[i]->techtree)) {
        delete tl;
        tl = new ThingLoader(llevel[i]->techtree);
        if (tiles) SDL_FreeSurface(tiles);
        tiles = NULL;
      }
    } else tl = new ThingLoader(llevel[i]->techtree);
    if (!tiles) {
     IMG_Init(IMG_INIT_PNG);
     SDL_Surface *img;
     if (tiles) SDL_FreeSurface(tiles);
     char pt[250];
     snprintf(pt,250,"%s-preview.png",llevel[i]->tiles);
     img=IMG_Load(pt);
     if (!img) throw Exiter("Could not load preview tiles");
     tiles=SDL_DisplayFormatAlpha(img);
     SDL_FreeSurface(img);
     IMG_Quit();
    }
//    SDL_FillRect(preview,NULL,SDL_MapRGBA(preview->format,200,100,100,200));

    SDL_Rect re;
    re.w = GRIDP*(llevel[i]->cf-llevel[i]->c0+1) + 2*PREVIEW_BORDER;;
    re.h = GRIDP*(llevel[i]->rf-llevel[i]->r0+1) + 2*PREVIEW_BORDER;;
    re.x=re.y=0;
    SDL_FillRect(preview[i],&re,SDL_MapRGBA(preview[i]->format,0,0,0,80-abs(i-2)*30));
//    re.x += 1; re.y += 1; re.w -= 2; re.h -= 2;
    re.x += 2*PREVIEW_BORDER/3; re.y += 2*PREVIEW_BORDER/3; re.w -= 4*PREVIEW_BORDER/3; re.h -= 4*PREVIEW_BORDER/3;
    SDL_FillRect(preview[i],&re,SDL_MapRGBA(preview[i]->format,200,100,100,200-abs(i-2)*70));
//    rectangleRGBA(preview,0,0,GRIDP*llevel[i]->cols+3,GRIDP*llevel[i]->rows+3,0,0,0,255);

    re.w = GRIDP;
    re.h = GRIDP;
//    printf("Drawing tiles...\n");
//    printf("Drawing preview rows %i-%i, cols %i-%i\n",llevel[i]->r0,llevel[i]->rf,llevel[i]->c0,llevel[i]->cf);
    for(int r=llevel[i]->r0; r<=llevel[i]->rf; r++) {
      for(int c=llevel[i]->c0; c<=llevel[i]->cf; c++) {
        re.x = (c-llevel[i]->c0)*GRIDP + PREVIEW_BORDER;
        re.y = (r-llevel[i]->r0)*GRIDP + PREVIEW_BORDER;
        /*
        if (tl->istower[llevel[i]->m(r,c).type]) {
        	int tt=llevel[i]->m(r,c).type;
        	llevel[i]->m(r,c).type=llevel[i]->m(r,c).origtype;
        	draw_thing(&re,preview,llevel[i]->m(r,c),text);
        	llevel[i]->m(r,c).type=tt;
        }
        draw_thing(&re,preview,llevel[i]->m(r,c),text);
        */
            int tt=llevel[i]->m(r,c).type;
            if (tl->istower[tt]) {
            	llevel[i]->m(r,c).type=llevel[i]->m(r,c).origtype;
            }
            if (detail<2) draw_thing(&re,preview[i],llevel[i]->m(r,c),text,i);
            else {
            // rounded corner tile blitting
        	int ttl, ttr, tbl, tbr;
        	ttl = ttr = tbl = tbr = llevel[i]->m(r,c).type;
                if (r>0 && c>0 && llevel[i]->m(r,c).origtype != llevel[i]->m(r-1,c).origtype
                               && llevel[i]->m(r,c).origtype != llevel[i]->m(r,c-1).origtype
                               && (llevel[i]->m(r,c).origtype == ' ' ||
                                  llevel[i]->m(r,c).origtype != llevel[i]->m(r-1,c-1).origtype)) {
                    if (llevel[i]->m(r-1,c).origtype == llevel[i]->m(r,c-1).origtype)
                	ttl = llevel[i]->m(r-1,c).origtype;
                }
                if (r>0 && c<llevel[i]->cols-1 && llevel[i]->m(r,c).origtype != llevel[i]->m(r-1,c).origtype
                               && llevel[i]->m(r,c).origtype != llevel[i]->m(r,c+1).origtype
                               && (llevel[i]->m(r,c).origtype == ' ' ||
                                   llevel[i]->m(r,c).origtype != llevel[i]->m(r-1,c+1).origtype)) {
                    if (llevel[i]->m(r-1,c).origtype == llevel[i]->m(r,c+1).origtype)
                	ttr = llevel[i]->m(r-1,c).origtype;
                }
                if (r<llevel[i]->rows-1 && c>0 && llevel[i]->m(r,c).origtype != llevel[i]->m(r+1,c).origtype
                               && llevel[i]->m(r,c).origtype != llevel[i]->m(r,c-1).origtype
                               && (llevel[i]->m(r,c).origtype == ' ' ||
                                llevel[i]->m(r,c).origtype != llevel[i]->m(r+1,c-1).origtype)) {
                    if (llevel[i]->m(r+1,c).origtype == llevel[i]->m(r,c-1).origtype)
                	tbl = llevel[i]->m(r+1,c).origtype;
                }
                if (r<llevel[i]->rows-1 && c<llevel[i]->cols-1 && llevel[i]->m(r,c).origtype != llevel[i]->m(r+1,c).origtype
                               && llevel[i]->m(r,c).origtype != llevel[i]->m(r,c+1).origtype
                               && (llevel[i]->m(r,c).origtype == ' ' ||
                                llevel[i]->m(r,c).origtype != llevel[i]->m(r+1,c+1).origtype)) {
                    if (llevel[i]->m(r+1,c).origtype == llevel[i]->m(r,c+1).origtype)
                	tbr = llevel[i]->m(r+1,c).origtype;
                }
        	draw_rounded_thing(&re,preview[i],llevel[i]->m(r,c),text, ttl, ttr, tbl, tbr, i);
            }
            if (tl->istower[tt]) {
        	llevel[i]->m(r,c).type=tt;
        	draw_thing(&re,preview[i],llevel[i]->m(r,c),text, i);
            }
      }
    }
    re.w = GRIDP*(llevel[i]->cf-llevel[i]->c0+1) + 2*PREVIEW_BORDER;;
    re.h = GRIDP*(llevel[i]->rf-llevel[i]->r0+1) + 2*PREVIEW_BORDER;;
    if (level+i-2 > maxlvl && !design) {
      boxRGBA(preview[i],0,0,re.w,re.h,0,0,100,100);
      text->drawtext_cc("Locked",preview[i],re.w/2,re.h/2,white,text->big);
    } else {
      text->drawtext_cc(llevel[i]->title,preview[i],re.w/2,re.h/3,white,text->tiny);
      if (scores) delete scores;
      scores = new Scores(lpdir[levelpack],level+i-2);
      char msg[6]="*****";
      msg[scores->stars(false)]=0;
      if (msg[0]) {
       int spx= text->drawtext_cx(msg,preview[i],re.w/2,3*re.h/5,silver,text->huge);
       msg[scores->stars(true)]=0;
       if (msg[0]) text->drawtext(msg,preview[i],spx,3*re.h/5,gold,text->huge);
      }
    }
  }
  if (scores) delete scores;
  scores = new Scores(lpdir[levelpack],level);
}

void Menu::draw_msg(SDL_Surface *surface, Text *text, const char *msg) {
    draw_msg_noflip(surface,text,msg);
    SDL_Flip(surface);
}
void Menu::draw_msg_noflip(SDL_Surface *surface, Text *text, const char *msg) {
// meh, transparent overlay sucks, not readable on crowded menubg
//    boxRGBA(surface,800,0,0,480,50,50,50,150);
    SDL_FillRect(surface,NULL,SDL_MapRGB(surface->format,0,0,0));
    text->drawtext_cc(msg,surface,400,240,white,text->huge);
}
void Menu::draw_menu(SDL_Surface *surface, Text *text, Sound *sound) {

  if (fadein && pos>=75) {fadein=false;}
  if (fadein && pos<50) boxRGBA(surface,0,0,800,480,0,0,0,250*(50-pos)/50);
//  if (pos==50) pos=0;

  if (plevel != level || plevelpack != levelpack) {
    draw_preview(text);
    plevel = level;
    plevelpack = levelpack;
  }
  if (speak_level) {
        char msg[50];
	snprintf(msg,50,"%i: %s",level,llevel[2]->title);
	if (sound) sound->speak(msg);
	speak_level=false;
  }

  pos += posd;
  if (pos > 299) pos = 0;

  xoffset = 100*sin((pos+75)*M_PI/150.0);
  yoffset = 25*sin(pos*M_PI/75.0);

  if (fadein) xoffset *= 1 + 5.0*((75.0-pos)/75.0);
  if (fadein) yoffset *= 1 + 5.0*((75.0-pos)/75.0);


//  int alpha = 100 + 100*sin(pos*M_PI/5.0);

//  text->drawtext_c("Microbes!",surface,350+pos,yoffset,white,text->huge);
  SDL_Rect re;
  re.x=203+xoffset;
  re.y=yoffset;
  re.w=393;
  re.h=96;
  if (!options && !playing && !info && !design && !hiscores) SDL_BlitSurface(title,NULL,surface,&re);

/*
  int p=0;
  if (fadein && pos<50) p=(50-pos);
  if (!design && !hiscores) {
    if (texts[9]==NULL) {
      texts[9] = text->rendertext("by _wb_",white,text->small);
    } else {
      text->drawrenderedtext_cc(texts[9],surface,750+p,465+p/2);
    }
  }
*/

  if (!design && !hiscores) {
    if (texts[9]==NULL) { 
      char msg[100];
      snprintf(msg,100,"Total: %i stars (%i gold, %i silver)",
               total_gold_stars+total_silver_stars,total_gold_stars,total_silver_stars);
      texts[9] = text->rendertext(msg,white,text->small);
    } else {
      text->drawrenderedtext_r(texts[9],surface,748-xoffset/2,455);
    }
  }

  if ((design && !design_options && sel==1) || (!options && !playing && !save_replay && !replays && !info && detail>0) || (hiscores)) {
   int i=0; 
   SDL_Rect rp;
   re.x=0;
   re.y=0;
   if (previewd>0.01) previewd-=0.05*previewd;
   else previewd=0;
   float ip=previewd*previewdir;
   while (i<5) {
    //float ip=(i==2?0:previewd*previewdir);
    if (!llevel[i] || (!llevel[i]->loaded && llevel[i]->nb_dests && (design?SELF_MADE:levelpack)==SELF_MADE)) {
      re.w=150;
      re.h=100;
    } else {
      re.w=GRIDP * (llevel[i]->cf-llevel[i]->c0+1) + 2*PREVIEW_BORDER;
      re.h=GRIDP * (llevel[i]->rf-llevel[i]->r0+1) + 2*PREVIEW_BORDER;
    }
    rp.x=400-re.w/2-xoffset+(i+ip-2)*150+yoffset*(i+ip-2)/2;
    rp.y=370-re.h/2+yoffset+(i+ip-2)*(i+ip-2)*(-20)+xoffset*(i+ip-2)/3;
    SDL_BlitSurface(preview[i],&re,surface,&rp);
    if (i==0) i=4;
    else if (i==4) i=1;
    else if (i==1) i=3;
    else if (i==3) i=2;
    else if (i==2) break;
   }
  }

  X=230-xoffset/3;
  Y=120-yoffset/2;
  SP=20 + 190/nbopts();
//  int sxo=abs(xoffset/5);
//  if (sxo>20) sxo=20;
  int RR = 15; //5 + sxo;
  BARH = 50; //40 + sxo;
  W = 340;
  if (hiscores) {
    Y -= 80;
    SP = 60;
  }
  if (options && !soundoptions) {
    Y -= 50;
    SP += 5;
  }
  if (options || save_replay) {
    X -= 30;
    W += 60;
  }
  if (info && !hiscores) {
    X += 20;
    W -= 40;
  }
  if (fadein) {
     SP += xoffset/16;
     Y -= xoffset/12;
  }

  bool mainm = (!design && !options && !info && !playing && !replays && !save_replay) || (hiscores);

//  roundedBoxRGBA(surface,X+W,Y+SP*sel-BARH/2,X,Y+SP*sel+BARH/2,RR,alpha,alpha,0,100);
  if (hiscores && !info) {
//    printf("hiscoresA\n");
    roundedBoxRGBA(surface,X+W+210,Y+SP*(8-diff)-55,X-200,Y+SP*(8-diff)+15,RR,0,0,0,100);
    roundedRectangleRGBA(surface,X+W+210,Y+SP*(8-diff)-55,X-200,Y+SP*(8-diff)+15,RR,255,255,0,255);
//    printf("hiscoresB\n");
  } else {
   if (mainm && sel==0) {
    roundedBoxRGBA(surface,X+W+50,Y+SP*sel-2*BARH/3,X-50,Y+SP*sel+2*BARH/3,RR,0,0,0,100);
    roundedRectangleRGBA(surface,X+W+50,Y+SP*sel-2*BARH/3,X-50,Y+SP*sel+2*BARH/3,RR,255,255,0,255);
   } else if (mainm && sel==1 && !hiscores) {
    roundedBoxRGBA(surface,X+W+30,Y+SP*sel-BARH/2,X-30,Y+SP*sel+BARH/2,RR,0,0,0,100);
    roundedRectangleRGBA(surface,X+W+30,Y+SP*sel-BARH/2,X-30,Y+SP*sel+BARH/2,RR,255,255,0,255);
   } else if (design_options && sel==2) {
    roundedBoxRGBA(surface,X+W+150,Y+SP*sel-BARH/2,X-150,Y+SP*sel+BARH/2+10,RR,0,0,0,100);
    roundedRectangleRGBA(surface,X+W+150,Y+SP*sel-BARH/2,X-150,Y+SP*sel+BARH/2+10,RR,255,255,0,255);
   } else if (options && !soundoptions && sel<3 && sel>0) {
    roundedBoxRGBA(surface,X+W,Y+SP*sel-(sel)*BARH/3-6,X,Y+SP*sel+(3-sel)*BARH/3+6,RR,0,0,0,100);
    roundedRectangleRGBA(surface,X+W,Y+SP*sel-(sel)*BARH/3-6,X,Y+SP*sel+(3-sel)*BARH/3+6,RR,255,255,0,255);
   } else {
    roundedBoxRGBA(surface,X+W,Y+SP*sel-BARH/2,X,Y+SP*sel+BARH/2,RR,0,0,0,100);
    roundedRectangleRGBA(surface,X+W,Y+SP*sel-BARH/2,X,Y+SP*sel+BARH/2,RR,255,255,0,255);
   }
  }
//  boxRGBA(surface,X+W,Y+SP*sel-BARH/2,X,Y+SP*sel+BARH/2,0,0,0,120);
//  for (int i=1; i<24; i++)
// rectangleRGBA(surface,X+W+i,Y+SP*sel-BARH/2-i,X-i,Y+SP*sel+BARH/2+i,0,0,0,120-5*i);
  char msg[80];
  if (replays || save_replay) {
    if (texts[7]==NULL) {
	char rsfilename[80];
	snprintf(rsfilename,80,"replays/%i",replay_slot);
	FILE *fp = fopen(rsfilename, "r");
	if (!fp) {
	  snprintf(msg,80,"Empty slot");
          texts[7] = text->rendertext(msg,grey,text->big);
          texts[8] = text->rendertext("This replay slot is not used.",grey,text->small);
	} else {
	  struct stat rsstat;
	  stat(rsfilename,&rsstat);
	  snprintf(msg,80,"%s",ctime(&rsstat.st_mtime));
	  rmnl(msg);
          texts[8] = text->rendertext(msg,gold,text->small);
	  char buff[200];
//	  char *b2;
//	  char *b3;
	  fgets(buff, 200, fp);
	  char rspack[21];
	  for (unsigned int i=0; i<20; i++) {
	    if(buff[i] == '\n') {
		rspack[i] = 0;
		break;
	    }
	    rspack[i]=buff[i];
	  }
	  rspack[20]=0;
	  fgets(buff, 200, fp);
	  int rslevelnb = strtol(buff,NULL,10);
	  snprintf(msg,80,"%s, Level %i",rspack,rslevelnb);
	  fclose(fp);
          texts[7] = text->rendertext(msg,gold,text->big);
	}
    }
  }
  if (replays) {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Replay slot %i",replay_slot);
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
    }
    if (texts[1]==NULL) {
     snprintf(msg,80,"Back");
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (sel==0) {
       re.x=X+(yoffset*((sel%2))*fadein/2)+5; re.y=Y+SP*(sel)-20;
    }
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
      re.x=X+(yoffset*((1%2))*fadein/2)+95; re.y=Y+SP*(1)-20;
  } else if (save_replay) {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Save replay to slot %i",replay_slot);
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
    }
    if (texts[1]==NULL) {
     snprintf(msg,80,"Don't save replay");
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (sel==0) {
       re.x=X+(yoffset*((sel%2))*fadein/2)+5; re.y=Y+SP*(sel)-20;
    }
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
      re.x=X+(yoffset*((1%2))*fadein/2)+35; re.y=Y+SP*(1)-20;
  } else if (hiscores) {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Level %i",level);
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
     snprintf(msg,80," %s ",llevel[2]->title);
     texts[7] = text->rendertext(msg,(sel==0?selectedcolor:white),text->small);
    }
    if (sel==0 && info) {
      if (level>1 || maxlvl>1) {
       re.x=X+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-30;
      }
    }
    if (texts[1]==NULL) {
     snprintf(msg,80,"Back");
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (info) {
     if (sel==1) {
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
     }
     re.x=X+(yoffset*((1%2))*fadein/2)+95; re.y=Y+SP*(1)-20;
    }
  } else if (info) {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Help");
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
    }
    if (texts[1]==NULL) {
     snprintf(msg,80,"Highscores");
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (texts[2]==NULL) {
     snprintf(msg,80,"Briefing");
     texts[2] = text->rendertext(msg,(levelpack==9?grey:(sel==2?selectedcolor:white)),text->big);
    }
    if (texts[3]==NULL) {
     snprintf(msg,80,"Story");
     texts[3] = text->rendertext(msg,(sel==3?selectedcolor:white),text->big);
    }
    if (texts[4]==NULL) {
     snprintf(msg,80,"Credits");
     texts[4] = text->rendertext(msg,(sel==4?selectedcolor:white),text->big);
    }
    if (texts[5]==NULL) {
     snprintf(msg,80,"Back");
     texts[5] = text->rendertext(msg,(sel==5?selectedcolor:white),text->big);
    }
      re.x=X+(yoffset*((5%2))*fadein/2)+65; re.y=Y+SP*(5)-20;
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
  } else if (options) {
   if (soundoptions) {
    if (texts[0]==NULL) {
     if (musicvol>0)
     snprintf(msg,80,"Music volume: %i",musicvol/10);
     else
     snprintf(msg,80,"Music disabled");
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
    }
    if (texts[1]==NULL) {
     if (fxvol>0)
     snprintf(msg,80,"Sound fx volume: %i",fxvol/10);
     else
     snprintf(msg,80,"Sound fx disabled");
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (texts[2]==NULL) {
     if (speechvol>0)
     snprintf(msg,80,"Speech volume: %i",speechvol/10);
     else
     snprintf(msg,80,"Speech disabled");
     texts[2] = text->rendertext(msg,(sel==2?selectedcolor:white),text->big);
    }
    if (texts[3]==NULL) {
     snprintf(msg,80,"Back");
     texts[3] = text->rendertext(msg,(sel==3?selectedcolor:white),text->big);
    }
    if (sel != 3) {
       bool left=false;
       bool right=false;
       if (sel==0) { left = (musicvol>0); right = (musicvol<120); }
       if (sel==1) { left = (fxvol>0); right = (fxvol<120); }
       if (sel==2) { left = (speechvol>0); right = (speechvol<120); }
       re.x=X+(yoffset*((sel%2))*fadein/2)+5; re.y=Y+SP*(sel)-20;
    }
    if (sel==3) {
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
    }
      re.x=X+(yoffset*((3%2))*fadein/2)+125; re.y=Y+SP*(3)-20;
   } else {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Difficulty: %s",diffname[diff]);
     texts[0] = text->rendertext(msg,(playing?grey:(sel==0?selectedcolor:white)),text->big);
    }
    if (texts[1]==NULL) {
     snprintf(msg,80,"Play when paused: %s",onoff[!realtime]);
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (texts[2]==NULL) {
     snprintf(msg,80,"Show paths: %s",onoff[paths]);
     texts[2] = text->rendertext(msg,(sel==2?selectedcolor:white),text->big);
    }
    if (texts[3]==NULL) {
     snprintf(msg,80,"Build confirmation: %s",onoff[bconfirm]);
     texts[3] = text->rendertext(msg,(sel==3?selectedcolor:white),text->big);
    }
    if (texts[4]==NULL) {
     snprintf(msg,80,"Gfx detail: %s",details[detail]);
     texts[4] = text->rendertext(msg,(sel==4?selectedcolor:white),text->big);
    }
    if (texts[5]==NULL) {
     snprintf(msg,80,"Volume settings");
     texts[5] = text->rendertext(msg,(sel==5?selectedcolor:white),text->big);
    }
    if (texts[6]==NULL) {
     snprintf(msg,80,"Menu background: %s",onoff[menubg]);
     texts[6] = text->rendertext(msg,(sel==6?selectedcolor:white),text->big);
    }
    if (texts[7]==NULL) {
     snprintf(msg,80,"Back");
     texts[7] = text->rendertext(msg,(sel==7?selectedcolor:white),text->big);
    }
    if (sel != 5 && sel != 7) {
       bool left=false;
       bool right=false;
       if (sel==0) { left = (diff>0); right = (diff<6); }
       if (sel==1) { left = !realtime; right = realtime; }
       if (sel==2) { left = paths; right = !paths; }
       if (sel==3) { left = bconfirm; right = !bconfirm; }
       if (sel==4) { left = (detail>0); right = (detail<3); }
       if (sel==6) { left = menubg; right = !menubg; }
       re.x=X+(yoffset*((sel%2))*fadein/2)+5; re.y=Y+SP*(sel)-20;
    }
    if (sel==5 || sel==7) {
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
    }
      re.x=X+(yoffset*((7%2))*fadein/2)+125; re.y=Y+SP*(7)-20;
   }
//    for (int i=0; i<=nbopts(); i++)
//      text->drawrenderedtext_cc(texts[i],surface,X+W/2+(yoffset*((i%2))*fadein/2),Y+SP*(i));
  } else {
   if (playing) {
    if (design && design_options) {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Map size: %ix%i",rows,cols);
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
    }
    if (texts[1]==NULL) {
     snprintf(msg,80,"Epidemics: %i",numwaves);
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (texts[2]==NULL) {
     snprintf(msg,80,"Map title:");
     texts[2] = text->rendertext(msg,(sel==2?selectedcolor:white),text->big);
     snprintf(msg,80," %s ",leveltitle);
     texts[6] = text->rendertext(msg,(sel==2?selectedcolor:white),text->small);
    }
    if (texts[3]==NULL) {
     snprintf(msg,80,"Initial lives: %i",initp);
     texts[3] = text->rendertext(msg,(sel==3?selectedcolor:white),text->big);
    }
    if (texts[4]==NULL) {
     snprintf(msg,80,"Initial energy: %i",initgold);
     texts[4] = text->rendertext(msg,(sel==4?selectedcolor:white),text->big);
    }
    if (sel<5 && sel !=2) {
       bool left=false;
       bool right=false;
       if (sel==0) { left = (cols>3); right = (cols<19); }
       if (sel==1) { left = (numwaves>5); right = (numwaves<300); }
       if (sel==3) { left = (initp>1); right = (initp<50); }
       if (sel==4) { left = (initgold>0); right = (initgold<10000); }
       re.x=X+(yoffset*((sel%2))*fadein/2)+5; re.y=Y+SP*(sel)-20;
    }
    if (sel==0) {
       if (rows>3) {
        re.x=X+(yoffset*((sel%2))*fadein/2)+13; re.y=Y+SP*(sel)-12-24;
       }
       if (rows<13) {
        re.x=X+(yoffset*((sel%2))*fadein/2)+13; re.y=Y+SP*(sel)-12+24;
       }
    }
    
    if (texts[5]==NULL) {
     snprintf(msg,80,"Back");
     texts[5] = text->rendertext(msg,(sel==5?selectedcolor:white),text->big);
    }
      re.x=X+(yoffset*((5%2))*fadein/2)+100; re.y=Y+SP*(5)-20;
    if (sel==5) {
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
    }
    } else if (design) {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Resume editing");
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
    }
      re.x=X+(yoffset*((0%2))*fadein/2)+10; re.y=Y+SP*(0)-20;
    if (texts[1]==NULL) {
     if (!llevel[2]->loaded && llevel[2]->nb_dests) {
       snprintf(msg,80,"Save to slot %i",level);
     } else {
       snprintf(msg,80,"Overwrite slot %i",level);
     }
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (sel==1) {
       re.x=X+(yoffset*((sel%2))*fadein/2)+5; re.y=Y+SP*(sel)-20;
    }
    if (texts[2]==NULL) {
     if (eedit)
       snprintf(msg,80,"Edit map");
     else
       snprintf(msg,80,"Edit epidemics");
     texts[2] = text->rendertext(msg,(sel==2?selectedcolor:white),text->big);
    }
    if (texts[3]==NULL) {
     snprintf(msg,80,"Edit metadata");
     texts[3] = text->rendertext(msg,(sel==3?selectedcolor:white),text->big);
    }
    if (texts[4]==NULL) {
     if (saved) {
       snprintf(msg,80,"Exit to menu");
     } else {
       snprintf(msg,80,"Exit (not saved!)");
     }
     texts[4] = text->rendertext(msg,(sel==4?selectedcolor:white),text->big);
    }
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
    } else {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Resume game");
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
    }
      re.x=X+(yoffset*((0%2))*fadein/2)+20; re.y=Y+SP*(0)-20;
    if (texts[1]==NULL) {
     snprintf(msg,80,"Restart level");
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (texts[2]==NULL) {
     snprintf(msg,80,"Info");
     texts[2] = text->rendertext(msg,(sel==2?selectedcolor:white),text->big);
    }
    if (texts[3]==NULL) {
     snprintf(msg,80,"Options");
     texts[3] = text->rendertext(msg,(sel==3?selectedcolor:white),text->big);
    }
    if (texts[4]==NULL) {
     snprintf(msg,80,"Exit to menu");
     texts[4] = text->rendertext(msg,(sel==4?selectedcolor:white),text->big);
    }
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;

    
    }
   } else {
    if (texts[0]==NULL) {
     snprintf(msg,80,"Play level %i",level);
     texts[0] = text->rendertext(msg,(sel==0?selectedcolor:white),text->big);
     snprintf(msg,80," %s ",llevel[2]->title);
     texts[7] = text->rendertext(msg,(sel==0?selectedcolor:white),text->small);
    }
    if (sel==0) {
      if (level>1 || maxlvl>1) {
       re.x=X+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-30;
      }
      re.x=X+W+(yoffset*((sel%2))*fadein/2)+5; re.y=Y+SP*(sel)-30;
    }
    if (texts[1]==NULL) {
     if (levelpack == SELF_MADE)
       snprintf(msg,80,"%s",lpname[levelpack]);
     else if (levelpack == 1) // tutorial
       snprintf(msg,80,"%s",lpname[levelpack]);
     else
       snprintf(msg,80,"Campaign: %s",lpname[levelpack]);
     texts[1] = text->rendertext(msg,(sel==1?selectedcolor:white),text->big);
    }
    if (sel==1) {
      if (levelpack>0 || maxlvlpack>0) {
       re.x=X+(yoffset*((sel%2))*fadein/2)-25; re.y=Y+SP*(sel)-20;
      }
    }
    if (texts[2]==NULL) {
     snprintf(msg,80,"Replays");
     texts[2] = text->rendertext(msg,(sel==2?selectedcolor:white),text->big);
    }
    if (sel>1) {
      re.x=X+W+(yoffset*((sel%2))*fadein/2)-45; re.y=Y+SP*(sel)-20;
    }
    if (texts[3]==NULL) {
     snprintf(msg,80,"Info");
     texts[3] = text->rendertext(msg,(sel==3?selectedcolor:white),text->big);
    }
    if (texts[4]==NULL) {
     snprintf(msg,80,"Options");
     texts[4] = text->rendertext(msg,(sel==4?selectedcolor:white),text->big);
    }
    if (texts[5]==NULL) {
     snprintf(msg,80,"Level editor");
     texts[5] = text->rendertext(msg,(sel==5?selectedcolor:white),text->big);
    }
    if (texts[6]==NULL) {
     snprintf(msg,80,"Exit");
     texts[6] = text->rendertext(msg,(sel==6?selectedcolor:white),text->big);
    }
      re.x=X+(yoffset*((6%2))*fadein/2)+100; re.y=Y+SP*(6)-20;
   }

  }
  if ((mainm && !hiscores) || (options && !soundoptions)) {
    if (texts[8]==NULL) {
     snprintf(msg,80,"***** ");
     int mp = diff-1;
     if (mp<0) mp=0;
     if (!mainm) {
     if (!realtime || paths)
       snprintf(&msg[mp],80," [Simple mode]");
     else
       snprintf(&msg[mp],80," [Advanced mode]");
     } else { msg[mp]=' '; msg[mp+1]=0; }
     texts[8] = text->rendertext(msg,(realtime && !paths?gold:silver),(mainm?text->big:text->small));
    }
  }
  for (int i=0; i<=nbopts(); i++) {
      if (mainm && !hiscores && sel==1 && i==1) {
      text->drawrenderedtext_lc(texts[i],surface,X+25+(yoffset*((i%2))*fadein/2),Y+SP*(i));
      } else
      text->drawrenderedtext_cc(texts[i],surface,X+W/2+(yoffset*((i%2))*fadein/2),Y+SP*(i)+(mainm && i==0?-10:0));
      if (hiscores && !info) break;
  }
  // web port: clickable arrows instead of Pandora d-pad hints
  if (!(hiscores && !info)) {
    for (int i=0; i<=nbopts(); i++) {
      bool l, r;
      if (!adjustable(i,l,r)) continue;
      int cy = Y+SP*i + (mainm && i==0 ? -10 : 0);
      int fx = (yoffset*((i%2))*fadein/2);
      int d = (mainm && i==0 ? 28 : 20);
      ui_draw_arrow(surface,false,X-d+fx,cy,sel==i,l);
      ui_draw_arrow(surface,true,X+W+d+fx,cy,sel==i,r);
    }
  }
  if (design_options)
      text->drawrenderedtext_cc(texts[6],surface,X+W/2+(yoffset*((2%2))*fadein/2),Y+SP*(2)+23);
  if (mainm) {
      text->drawrenderedtext_cc(texts[7],surface,X+W/2+(yoffset*((2%2))*fadein/2),Y+16);
      if (sel==0)
        text->drawrenderedtext_r(texts[8],surface,X+W+(yoffset*((2%2))*fadein/2)+40,Y+5);
  }
  if (save_replay || replays) {
      text->drawrenderedtext_cc(texts[7],surface,X+W/2+(yoffset*((2%2))*fadein/2),Y+80);
      text->drawrenderedtext_cc(texts[8],surface,X+W/2+(yoffset*((2%2))*fadein/2),Y+110);
  }
  if (options && !soundoptions)
      text->drawrenderedtext_cc(texts[8],surface,X+W/2+(yoffset*((2%2))*fadein/2),Y+SP+26);


  if (hiscores || tempscores) {
    int oldSP=SP;
    if (tempscores && !hiscores) {
	Y -= 80;
	SP = 60;
	roundedBoxRGBA(surface,X+W/2-380+(yoffset*fadein/2),Y+30,X+W/2+380+(yoffset*fadein/2),Y+7*SP,10,0,0,0,120);
	roundedRectangleRGBA(surface,X+W/2-380+(yoffset*fadein/2),Y+30,X+W/2+380+(yoffset*fadein/2),Y+7*SP,10,255,255,0,255);
    }
    Score *sc;
    bool nohs=true;
    for (int i=1; i<=6; i++) {
      sc = scores->hiScore(i);
      bool hl=false;
      if (!info && i==diff && !tempscores) hl=true;
      if (sc) {
        if (sc->won) {
          char str[6]="*****";
          str[i-1]=0;
          if (str[0])
            text->drawtext_r(str,surface,X-W/5-5+(yoffset*((i%2))*fadein/2),Y+SP*(8-i)-38,(sc->used_nonrt?silver:gold),text->huge);
        }
        if (hl)
        text->drawtext("(Type your name)",surface,X-W/5+30+(yoffset*((i%2))*fadein/2),Y+SP*(8-i)-50,grey,text->small);
        if (hl) strcpy(msg,myname);
        else strcpy(msg,sc->name);
        if (msg[0])
        text->drawtext(msg,surface,X-W/5+10+(yoffset*((i%2))*fadein/2),Y+SP*(8-i)-30,(hl?selectedcolor:white),text->big);
        if (sc->used_nonrt) {
           snprintf(msg,80,"%s (simple mode)",diffname[sc->difficulty]);
        } else {
           snprintf(msg,80,"%s (advanced mode)",diffname[sc->difficulty]);
        }
        text->drawtext(msg,surface,X+2*W/3+(yoffset*((i%2))*fadein/2),Y+SP*(8-i)-30,white,text->small);
        if (sc->won) {
           snprintf(msg,80,"Won, %i lives and %i energy left",sc->lives,sc->energy);
        } else {
           snprintf(msg,80,"Survived %i epidemics",sc->waves);
        }
        text->drawtext(msg,surface,X+2*W/3+(yoffset*((i%2))*fadein/2),Y+SP*(8-i)-10,white,text->small);
        nohs=false;
      }
    }
    if (nohs) text->drawtext_c("No highscores for this level",surface,X+W/2+(yoffset*fadein/2),Y+SP*(5),white,text->big);
    if (tempscores && !hiscores) {
	Y += 80;
	SP = oldSP;
    }
  }
//  SDL_Flip(surface);
}
// web port: which menu row is at (x,y), or -1
int Menu::row_at(int x, int y) {
    if (SP <= 0) return -1;
    int r = (int) floor((y-Y)/SP + 0.5);
    if (r < 0 || r > nbopts()) return -1;
    if (fabs(y - (Y+SP*r)) > (SP > BARH ? BARH/2+6 : SP/2)) return -1;
    if (x < X-60 || x > X+W+60) return -1;
    return r;
}

// web port: whether a row has a value that can be changed with left/right (and which way)
bool Menu::adjustable(int i, bool &l, bool &r) {
    l = r = false;
    if (replays || save_replay) {
	if (i != 0) return false;
	l = replay_slot > 0; r = replay_slot < 100; return true;
    }
    if (hiscores) {
	if (!info || i != 0 || !(level>1 || maxlvl>1)) return false;
	l = level > 1; r = level < maxlvl; return true;
    }
    if (info) return false;
    if (options) {
	if (soundoptions) {
	    switch (i) {
		case 0: l = musicvol>0; r = musicvol<120; return true;
		case 1: l = fxvol>0; r = fxvol<120; return true;
		case 2: l = speechvol>0; r = speechvol<120; return true;
		default: return false;
	    }
	}
	switch (i) {
	    case 0: if (playing) return false; l = diff>0; r = diff<6; return true;
	    case 1: l = !realtime; r = realtime; return true;
	    case 2: l = paths; r = !paths; return true;
	    case 3: l = bconfirm; r = !bconfirm; return true;
	    case 4: l = detail>0; r = detail<3; return true;
	    case 6: l = menubg; r = !menubg; return true;
	    default: return false;
	}
    }
    if (playing) {
	if (design && design_options) {
	    switch (i) {
		case 0: l = cols>3; r = cols<19; return true;
		case 1: l = numwaves>5; r = numwaves<300; return true;
		case 3: l = initp>1; r = initp<50; return true;
		case 4: l = initgold>0; r = initgold<10000; return true;
		default: return false;
	    }
	}
	if (design && i == 1) { l = level>1; r = level<100; return true; }
	return false;
    }
    if (i == 0 && (level>1 || maxlvl>1)) { l = level>1; r = level<maxlvl; return true; }
    if (i == 1 && (levelpack>0 || maxlvlpack>0)) { l = levelpack>0; r = levelpack<maxlvlpack; return true; }
    return false;
}

// web port: highlight the row under the mouse pointer
void Menu::hover(int x, int y) {
    if (hiscores && !info) return;
    int r = row_at(x,y);
    if (r >= 0 && r != sel) { sel = r; reset_texts(); }
}

int Menu::do_click(int x, int y, Sound *sound) {
    if (hiscores && !info) {
	// entering a new highscore: no keyboard needed
	web_prompt_name(myname, 20);
	reset_texts();
	return move(K1_RETURN,sound);
    }
    int r = row_at(x,y);
    if (r < 0) return 0;
    if (r != sel) { sel = r; reset_texts(); }
    bool l, rr;
    bool adj = adjustable(sel,l,rr);
    if (x < X) return adj ? move(K1_LEFT,sound) : 0;
    if (x > X+W) return adj ? move(K1_RIGHT,sound) : 0;
    bool mainm = !design && !options && !info && !playing && !replays && !save_replay && !hiscores;
    if (mainm && sel == 1) return move(K1_RIGHT,sound);  // campaign: cycle through them
    return move(K1_RETURN,sound);
}
int Menu::move(SDLKey k, Sound *sound) {
    reset_texts();
    char mmsg[80];
    if (hiscores && !info) {
       switch(k) {
	//case K1_HOME:
	case K1_END:
	//case K1_PAGEUP:
	//case K1_PAGEDOWN:
	case K1_RETURN:
	    if (!scores->hiScore(diff)) return 0;
	    strcpy(scores->hiScore(diff)->name,myname);
	    scores->saveScores(lpdir[levelpack],level);
	    compute_total_stars();
	    hiscores=false; return -17;
	default: return 0;
       }
    }
    switch(k) {
	case K1_UP: sel--; break;
	case K1_DOWN: sel++; break;
	case K1_LEFT: 
		if ((replays||save_replay)) {
		    if (sel==0) replay_slot--;
		} else if (hiscores && sel==0) {
		    level--; previewdir=-1; previewd=1.0; speak_level=true;
	        } else if(!playing && !options && !info) {
	            switch(sel) {
	                case 0: level--; previewdir=-1; previewd=1.0; speak_level=true; break;
	                case 1: levelpack--; level=1; speak_levelpack=true; break;
	            }
		} else if(options && !soundoptions) {
	    	    switch (sel) {
	                case 0: if (!playing) {diff--; speak_diff=true;} break;
	    		case 1: realtime=!realtime; break;
			case 2: paths=!paths; break;
			case 3: bconfirm=!bconfirm; break;
			case 4: detail--; speak_detail=true; break;
			case 6: menubg=!menubg; break;
	    	    }
	        } else if (soundoptions) {
	    	    switch (sel) {
			case 0: musicvol-= 10; break;
			case 1: fxvol-= 10; speak_fxvol=true; break;
			case 2: speechvol-= 10; speak_speechvol=true; break;
	    	    }
		    if (sound) sound->volume(musicvol,fxvol,speechvol);
	        } else if (design) {
	            switch(sel) {
	                case 0: if (design_options) return move(K1_HOME,sound); break;
	                case 1: if (design_options) numwaves--; else {level--; previewdir=-1; previewd=1.0; }break;
	                case 3: if (design_options) initp--; break;
	                case 4: if (design_options) initgold -= 25; break;
	            }
	        }
		break;
	case K1_RIGHT:
		if ((replays||save_replay)) {
		    if (sel==0) replay_slot++;
		} else if (hiscores && sel==0) {
		    level++; previewdir=1; previewd=1.0; speak_level=true;
		} else if(!playing && !options && !info) {
	            switch(sel) {
	                case 0: level++; previewdir=1; previewd=1.0; speak_level=true; break;
	                case 1: levelpack++; level=1; speak_levelpack=true; break;
	            }
	        } else if(options && !soundoptions) {
	    	    switch (sel) {
	                case 0: if(!playing) {diff++; speak_diff=true;} break;
	    		case 1: realtime=!realtime; break;
			case 2: paths=!paths; break;
			case 3: bconfirm=!bconfirm; break;
			case 4: detail++; speak_detail=true; break;
			case 6: menubg=!menubg; break;
	    	    }
	        } else if (soundoptions) {
	    	    switch (sel) {
			case 0: musicvol+= 10; break;
			case 1: fxvol+= 10;  speak_fxvol=true; break;
			case 2: speechvol+= 10;  speak_speechvol=true; break;
	    	    }
		    if (sound) sound->volume(musicvol,fxvol,speechvol);
	        } else if (design) {
	            switch(sel) {
	                case 0: if (design_options) return move(K1_END,sound); break;
	                case 1: if (design_options) numwaves++; else {level++; previewdir=1; previewd=1.0; } break;
	                case 3: if (design_options) initp++; break;
	                case 4: if (design_options) initgold += 25; break;
	            }
	        }
	        break;
	case K1_HOME:
	case K1_END:
	case K1_PAGEUP:
	case K1_PAGEDOWN:
	case K1_RETURN:
	if ((replays||save_replay) && sel==0 && k == K1_PAGEUP) {
	    replay_slot-=10;
	} else if ((replays||save_replay) && sel==0 && k == K1_PAGEDOWN) {
	    replay_slot+=10;
	} else if (save_replay) {
	    if (k==K1_HOME) return -19;
	    if (k==K1_END || k==K1_RETURN) {
	     save_replay=false;
	     if (sel==0) return -15;
	     else return -18;
	    }
	} else if (replays) {
	    if (sel==0 && (k==K1_END || k==K1_RETURN)) return -16;
	    if (sel==1 || (k==K1_HOME) ) { replays=false; sel=2; pos=50; fadein=true; }
	} else if (hiscores) {
	  if (k == K1_HOME || (sel==1 && (k==K1_END || k==K1_RETURN))) {
	    hiscores=false; sel=1; pos=50; fadein=true;
	  }
	} else if (info) {
	  if (k==K1_HOME) {k = K1_END; sel=5;}
	  if (k==K1_END || k==K1_RETURN) {
	   switch(sel) {
	    case 0: if (sound) sound->speak("Help."); return -1; break;
	    case 1: if (sound) sound->speak("Highscores."); hiscores=true; sel=0;
			pos=50; fadein=true;
			return -6; break;
	    case 2: if (levelpack != 9) {if (sound) sound->speak("Briefing."); return -7;} break;
	    case 3: if (sound) sound->speak("Story."); return -4; break;
	    case 4: if (sound) sound->speak("Credits."); return -5; break;
	    case 5: info=false; sel=3-playing; pos=50; fadein=true; break;
	    default: break;
	   }
	  }
	} else if (options) {
	 if (soundoptions) {
	  if (k==K1_HOME) {k = K1_END; sel=3;}
	  if (k==K1_END || k==K1_RETURN) {
	   switch(sel) {
	    case 3: soundoptions=false; sel=5; pos=50; fadein=true; break;
	    default: break;
	   }
	  }
	 } else {
	  if (k==K1_HOME) {k = K1_END; sel=7;}
	  if (k==K1_END || k==K1_RETURN) {
	   switch(sel) {
	    case 0: if(!playing) {diff++; speak_diff=true;} break;
	    case 1: realtime=!realtime;
	    snprintf(mmsg,80,"Real-time %s",onoff[realtime]);
	    if (sound) sound->speak(mmsg);
	    break;
	    case 2: paths=!paths;
	    snprintf(mmsg,80,"Paths %s",onoff[paths]);
	    if (sound) sound->speak(mmsg);
	    break;
	    case 3: bconfirm=!bconfirm;
	    snprintf(mmsg,80,"Build confirmation %s",onoff[bconfirm]);
	    if (sound) sound->speak(mmsg);
	    break;
	    case 4: detail++; speak_detail=true; break;
	    case 5: if (sound) sound->speak("Volume settings."); soundoptions=true; sel=0; pos=50; fadein=true;break;
	    case 6: menubg=!menubg;
	    snprintf(mmsg,80,"Menu background %s",onoff[menubg]);
	    if (sound) sound->speak(mmsg);
	    break;
	    case 7: options=false; sel=4-playing; pos=50; fadein=true; break;
	    default: break;
	   }
	  }
	 }
	} else {
	 if (playing) {
	  if (design && design_options) {
	   if (k==K1_HOME && sel==2) {k = K1_END; sel=5;}
	   switch(sel) {
	    case 0: 
		if (k == K1_HOME && cols > 3) {
		    cols--;
		    if (sound) sound->speak("Less wide."); 
		} else if (k == K1_END && cols < 19) {
		    cols++;
		    if (sound) sound->speak("Wider."); 
		} else if (k == K1_PAGEUP && rows > 3) {
		    rows--;
		    if (sound) sound->speak("Less high."); 
		} else if (k == K1_PAGEDOWN && rows < 13) {
		    rows++;
		    if (sound) sound->speak("Higher."); 
		}
		//sound->speak("Resize."); 
		return -11; 
		break;


	    case 1: if (k == K1_HOME || k == K1_PAGEUP) numwaves -= 10;
		    else numwaves += 10;
		    break;
	    case 2: break;
	    case 3: if (k == K1_HOME || k == K1_PAGEUP) initp -= 5;
		    else initp += 5;
		    break;
	    case 4: if (k == K1_HOME || k == K1_PAGEUP) initgold -= 100;
		    else initgold += 100;
		    break;
	    case 5: design_options=false; break;
	    default: break;
	   }
	  } else if (design) {
	   if (k==K1_HOME) {k = K1_END; sel=0;}
	   if (k==K1_END || k==K1_RETURN || (sel==1)) {
	   switch(sel) {
	    case 0: saved=false; return 1; break;
	    case 1:
		if (k == K1_PAGEDOWN) {
		    level+=5; previewdir=1; previewd=3.0; 
		} else if (k == K1_PAGEUP) {
		    level-=5; previewdir=-1; previewd=3.0; 
		} else {
		    if (sound) sound->speak("Saving"); saved=true; return -500+level;
		}
		break;
	    case 2: if (eedit && sound) sound->speak("Edit map."); else if (sound) sound->speak("Edit epidemics."); eedit = !eedit; saved=false; return -10; break;
	    case 3: if (sound) sound->speak("Edit metadata."); design_options=true; saved=false; sel=0; break;
	    case 4: if (sound) sound->playmusic(MENUMUSIC); design=false; eedit=false;sel=0; pos=50; fadein=true; plevelpack=-1; return -2; break;
	    default: break;
	   }
	   }
	  } else {
	  if (k==K1_HOME) {k = K1_END; sel=0;}
	  if (k==K1_END || k==K1_RETURN) {
	   switch(sel) {
	    case 0: if (sound) sound->speak("Resuming."); return 1; break;
	    case 1: if (sound) sound->speak("Restarting."); return -3; break;
	    case 2: if (sound) sound->speak("Info."); info=true; sel=0; pos=50; fadein=true; break;
	//    case 2: if (sound) sound->speak("Help."); return -1; break;
	    case 3: if (sound) sound->speak("Options."); options=true; sel=0; pos=50; fadein=true; break;
	    case 4: sel=0; pos=50; fadein=true; return -2; break;
	    default: break;
	   }
	  }
	  }
	 } else {
	  if (k==K1_END || k==K1_RETURN || (sel == 0 && k != K1_HOME)) {
	  switch(sel) {
	    case 0: 
		if (k == K1_PAGEDOWN) {
		    level=(1+level/5)*5; clip(level,1,maxlvl); previewdir=1; previewd=3.0; speak_level=true;
		} else if (k == K1_PAGEUP) {
		    level=(-1+level/5)*5; clip(level,1,maxlvl); previewdir=-1; previewd=3.0; speak_level=true;
		} else return level;
		break;
	    case 1: break;
	    //levelpack++; speak_levelpack=true;break;
	    case 2: if (sound) sound->speak("Replays.");replays=true; sel=0; pos=50; fadein=true; break;
	    case 3: if (sound) sound->speak("Info."); info=true; sel=0; pos=50; fadein=true; break;
	    case 4: if (sound) sound->speak("Options."); options=true; sel=0; pos=50; fadein=true; break;
	    case 5: if (sound) sound->speak("Level editor.");design=true; return level; break;
	    case 6: if (sound) sound->speak("Bye bye."); 
		    throw Exiter("Chose exit in menu");
	    default: break;
	  }
	  }
	 }
	}
	  break;
	default: break;
    }
    if (sel<0) sel=nbopts();
    if (sel>nbopts()) sel=0;
    if (diff>6) diff=0;
    if (diff<0) diff=6;
    if (detail>3) detail=3;
    if (detail<0) detail=0;
    if (musicvol<0) musicvol=0;
    if (fxvol<0) fxvol=0;
    if (speechvol<0) speechvol=0;
    if (musicvol>120) musicvol=120;
    if (fxvol>120) fxvol=120;
    if (speechvol>120) speechvol=120;
    clip(numwaves,5,300);
    clip(initp,1,50);
    clip(initgold,0,10000);
    clip(replay_slot,0,100);
    if (level<1) { if (design) level=100; else level=maxlvl; }
    if (level>maxlvl && !design) level=1;
    if (level>100 && design) level=1;
    if (levelpack<0) levelpack=maxlvlpack;
    if (speak_levelpack) {
        char msg[50];
	if (levelpack>maxlvlpack && levelpack<10) {
	    snprintf(msg,50,"Next level pack is locked.");
	    levelpack=maxlvlpack;
	} else {
	    if (levelpack>maxlvlpack) levelpack=0;
	    snprintf(msg,50,"%s.",lpname[levelpack]);
	}
	if (sound) sound->speak(msg);
	speak_levelpack=false;
    }
    if (levelpack>maxlvlpack) levelpack=0;
    if (speak_diff) {
        char msg[50];
	snprintf(msg,50,"%s.",diffname[diff]);
	if (sound) sound->speak(msg);
	speak_diff=false;
    }
    if (speak_detail) {
        char msg[50];
	snprintf(msg,50,"Detail: %s.",details[detail]);
	if (sound) sound->speak(msg);
	speak_detail=false;
    }
    if (speak_fxvol) {
	if (sound) sound->playsound('T',127);
	speak_fxvol=false;
    }
    if (speak_speechvol) {
        char msg[50];
	snprintf(msg,50,"Speech volume: %i",speechvol/10);
	if (sound) sound->speak(msg);
	speak_speechvol=false;
    }

    return 0;
}
void Menu::reset_texts() {
    for (int i=0; i<9; i++) {
    	if (texts[i]!=NULL) SDL_FreeSurface(texts[i]);
    	texts[i]=NULL;
    }
}
void Menu::compute_total_stars() {
	char buff[200];
#ifdef __EMSCRIPTEN__
	// was: ./collect_hiscores (a shell script around hiscores-tool)
	(void)buff;
	total_silver_stars = 0; total_gold_stars = 0;
	const char *packs[] = {"Microbes", "Microbes2", "Microbes3", "Tutorial"};
	for (int p = 0; p < 4; p++) {
	    for (int nb = -1; nb < 100; nb++) {
		char fn[200];
		snprintf(fn, sizeof fn, "levels/%s/scores-level%i", packs[p], nb);
		FILE *t = fopen(fn, "r");
		if (!t) continue;
		fclose(t);
		Scores s;
		s.initScores(fn);
		total_silver_stars += s.stars(false);
		total_gold_stars += s.stars(true);
	    }
	}
#else
	system("./collect_hiscores > total_stars &");
	FILE *fp = fopen("total_stars", "r");
	if (fp) {
	    fgets(buff, 200, fp);
	    total_silver_stars=strtol(buff,NULL,10);
	    fgets(buff, 200, fp);
	    total_gold_stars=strtol(buff,NULL,10);
	    fclose(fp);
	}
#endif
	texts[9]=NULL;
}

Menu::Menu() {
    sel=0;
    level=1;
    maxlvl=1;
    levelpack=1;
    maxlvlpack=1;
    diff=2;
    pos=0;
    posd=1;
    playing=false;
    realtime=true;
    bconfirm=false;
    paths=true;
    detail=3;  // web: full detail by default (was 2 on the Pandora)
    options=false;
    soundoptions=false;
    eedit=false;
    design=false;
    design_options=false;
    saved=false;
    hiscores=false;
    replays=false;
    save_replay=false;
    replay_slot=0;
    musicvol=80;
    fxvol=80;
    speechvol=80;
    xoffset=yoffset=0;
    X=Y=SP=BARH=W=0;
    llevel[0]=llevel[1]=llevel[2]=llevel[3]=llevel[4]=NULL;
    tl=NULL;
    tiles=NULL;
    scores=NULL;
    plevel=0;
    plevelpack=0;
    fadein=true;
    speak_diff=false;
    speak_level=false;
    speak_levelpack=false;
    speak_fxvol=false;
    speak_speechvol=false;
    speak_detail=false;
    info=false;
    menubg=true;
    rows=0;
    cols=0;
    numwaves=0;
    initgold=0;
    initp=10;
    for (int i=0; i<10; i++) texts[i]=NULL;
    for (int i=0; i<20; i++) lpname[i][0]=0;
    myname[0]=0;
    tempscores=false;
    total_gold_stars=total_silver_stars=0;

    IMG_Init(IMG_INIT_PNG);
    SDL_Surface *img;
    img=IMG_Load("data/microbes.png");
    title=SDL_DisplayFormatAlpha(img);
    SDL_FreeSurface(img);
    img=IMG_Load("data/bg-preview.png");
    preview[0]=SDL_DisplayFormatAlpha(img);
    preview[1]=SDL_DisplayFormatAlpha(img);
    preview[2]=SDL_DisplayFormatAlpha(img);
    preview[3]=SDL_DisplayFormatAlpha(img);
    preview[4]=SDL_DisplayFormatAlpha(img);
    previewd=0;
    previewdir=0;
    SDL_FreeSurface(img);
    int i=0;
    img=IMG_Load("data/guihints/keyfn-esc.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/dpad-left.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/dpad-right.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/dpad-leftright.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/game-a.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/game-b.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/game-x-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/game-y-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/keyfn-esc-tr.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/select-tr.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    img=IMG_Load("data/guihints/select.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
    IMG_Quit();
    compute_total_stars();
}