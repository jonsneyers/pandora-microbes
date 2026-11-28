#include "board.h"

static const SDL_Color white = {255,255,255};
static const SDL_Color red = {255,100,50};
static const SDL_Color green = {100,255,50};
static const SDL_Color grey = {155,155,155};
static const SDL_Color black = {0,0,0};

#define BUILDMENU_Y 310
#define BUILDMENU_LDY 10
#define BUILDMENU_S (GRID+4)
#define BUILDMENU_LDS (GRID+5)
Uint32 Game::mrand() {
//return rand();
    mrandnb = mrandnb * 1664525 + 1013904223;
//    if (mrandnb) mrandnb = mrandnb * 48271 % 2147483647;
//    else mrandnb = SDL_GetTicks(); //time(NULL);
    return mrandnb;
}
// my deterministic rand()
Uint32 Game::mdrand() {
    mdrandnb = mdrandnb * 1664525 + 1013904223;
//    printf("mdrand=%u\n",mdrandnb);
    return mdrandnb;
}

void Game::draw_buildmenu(SDL_Surface *surface, const Thing &t, Text *text) {
  SDL_Rect re;
  SDL_Rect sre;
//  printf("Drawing buildmenu\n");
  if (design) {
    re.x = SCREENWIDTH-INFOWIDTH;
    re.y = 0;
    re.w = INFOWIDTH;
    re.h = SCREENHEIGHT;
    SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,0,0,0));
  } else {
    re.x = 0;
    re.y = 0;
    re.w = SCREENWIDTH-INFOWIDTH;
    re.h = SCREENHEIGHT;
    SDL_SetClipRect(surface,&re);
    circleRGBA(surface,level->x+sc*GRID+GRID/2+otre.x,level->y+sr*GRID+GRID/2+otre.y,sqrt(tl->brange[buildwhat[buildsel]])*GRID,255,100,100,150);
    circleRGBA(surface,level->x+sc*GRID+GRID/2+otre.x,level->y+sr*GRID+GRID/2+otre.y,sqrt(tl->brange[buildwhat[buildsel]]*RANGE_MODE1)*GRID,255,100,100,100);
    if (tl->maxmode[buildwhat[buildsel]]>5)
      circleRGBA(surface,level->x+sc*GRID+GRID/2+otre.x,level->y+sr*GRID+GRID/2+otre.y,sqrt(tl->brange[buildwhat[buildsel]]*RANGE_MODE6)*GRID,255,100,100,70);
    SDL_SetClipRect(surface,NULL);
  }


  if (!tinfo_changed) return;
  re.x = SCREENWIDTH-INFOWIDTH+5;
  re.y = 0;
  re.h = re.w = GRID;
  Thing dt;
  if (!design) {
   text->drawtext_c("Build",surface,SCREENWIDTH-INFOWIDTH/2,84,white,text->big);
  }
  if (buildpos) {
   text->drawtext_c("Choose a place",surface,SCREENWIDTH-INFOWIDTH/2,380,white,text->tiny);
  } else {
   for(int i=0; i<= buildopts; i++) {
    if (design)
      re.y = BUILDMENU_LDY + BUILDMENU_LDS*i;
    else
      re.y = buildmenu_y() + BUILDMENU_S*i;
    dt.type = buildwhat[i];
//    printf("Buildmenu option %i (%c)\n",i,dt.type);
    if (i==buildsel && !bB) {
	roundedBoxRGBA(surface,re.x+INFOWIDTH-6,re.y-2,re.x-5,re.y+GRID+1,10,255,0,0,150);
	roundedRectangleRGBA(surface,re.x+INFOWIDTH-6,re.y-2,re.x-5,re.y+GRID+1,10,255,255,0,255);
    }
    if (bB) {
	sre.x=776;
	sre.y=re.y+6;
	int gh=GHDU+i;
	if (buildopts==2) {
	    if (i==1) gh = GHDLR;
	    if (i==2) gh = GHDD;
	}
	if (buildopts==1) {
	    if (i==1) gh = GHDD;
	}
	if (buildopts==0) {
	    gh = GHDA;
	}
	SDL_BlitSurface(guihints[gh],NULL,surface,&sre);
    }
    draw_thing(&re,surface,dt,text);
    SDL_Color color;
    if (design || cost(dt.type)<=gold) color=white;
    else color=black;
    text->drawtext(tl->name[dt.type],surface,re.x+GRID+10,re.y+design*8,color,text->tiny);
    if (!design) {
      char msg[80];
      snprintf(msg,80,"-%i energy",cost(dt.type));
      text->drawtext(msg,surface,re.x+GRID+30,re.y+15,color,text->tiny);
    }
   }
  }
  if (!design) {
    dt.type=buildwhat[buildsel];
    draw_info(surface,dt,text);
  }
}
void Game::draw_info(SDL_Surface *surface, const Thing &t, Text *text) {
  if (tl->istower[t.type] && !buildmenu) {
        SDL_Rect re;
	re.x = 0;
	re.y = 0;
	re.w = SCREENWIDTH-INFOWIDTH;
	re.h = SCREENHEIGHT;
        SDL_SetClipRect(surface,&re);
        filledCircleRGBA(surface,level->x+t.c*GRID+GRID/2+t.coff+otre.x,level->y+t.r*GRID+GRID/2+t.roff+otre.y,sqrt(tl->range(t))*GRID,255,255,255,80);
        if (detail>0)
        circleRGBA(surface,level->x+t.c*GRID+GRID/2+t.coff+otre.x,level->y+t.r*GRID+GRID/2+t.roff+otre.y,sqrt(tl->range(t))*GRID,255,100,100,150);
        SDL_SetClipRect(surface,NULL);
  }
  if (!tinfo_changed) return;

  SDL_Rect re;
  SDL_Rect sre;
  re.x = SCREENWIDTH-INFOWIDTH+(INFOWIDTH-GRID)/2;
  re.y = 120;
  re.h = re.w = GRID;
  draw_thing(&re,surface,t,text);
  text->drawtext_cc(tl->name[t.type],surface,re.x+GRID/2,150+GRID-buildmenu*20,white,text->small);
  char msg[80];
  char *dp = tl->desc[t.type];
  int line=0;
  int correction=0;
  for (unsigned int i=0; i<80; i++) {
     if (dp[0]=='\t' || dp[0]==0) {
        msg[i]=0;
        if (dp[0]=='\t' && !buildmenu) correction = -10;
	text->drawtext_cc(msg,surface,re.x+GRID/2,180+GRID-buildmenu*30+line*12+correction,white,text->tiny);
	if (dp[0]==0) break;
	line++;
        i=-1;
     } else {
	msg[i]=dp[0];
     }
     dp++;
  }
  if (tl->istower[t.type]) {
   if (!buildmenu) {
   	for (int j=0; j<26; j++) {
	    if (shortcuts[j] == (char) t.type) {
		re.x = SCREENWIDTH-44;
		re.y = 112;
		SDL_BlitSurface(guihints[16+j],NULL,surface,&re);
	    }
	}

    re.x = SCREENWIDTH-INFOWIDTH+10;
    re.w = INFOWIDTH-20;
    re.y = 230;
    re.h = 25;
    SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,0,0,80));
    re.x += 1;
    re.y += 1;
    re.h -= 2;
    re.w = (INFOWIDTH-22)*t.hp/tl->maxhp(t);
    SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,0,0,255));
    re.x = SCREENWIDTH-INFOWIDTH+(INFOWIDTH-GRID)/2;
    snprintf(msg,80,"HP: %i/%i",t.hp,tl->maxhp(t));
    text->drawtext_c(msg,surface,re.x+GRID/2,231,white,text->small);
   } else {
    snprintf(msg,80,"HP: %i",tl->maxhp(t));
    text->drawtext_c(msg,surface,re.x+GRID/2,200,white,text->tiny);
   }
    if(tl->expfactor[t.type] && t.exp){
      snprintf(msg,80,"Killed %i microbes",t.exp);
      text->drawtext_c(msg,surface,re.x+GRID/2,290-buildmenu*70,white,text->tiny);
    }
    if(tl->range(t)){
      snprintf(msg,80,"Range: %.2f",sqrt(tl->range(t)));
      text->drawtext_c(msg,surface,re.x+GRID/2,305-buildmenu*70,white,text->tiny);
    }
    if(tl->dmg(t)){
      snprintf(msg,80,"Damage/second: %i",(int)(tl->dmg(t)*FPS));
      text->drawtext_c(msg,surface,re.x+GRID/2,320-buildmenu*70,white,text->tiny);
    }
    if(tl->healing(t)){
      snprintf(msg,80,"Healing/sec: %i",(int) (tl->healing(t)*FPS));
      text->drawtext_c(msg,surface,re.x+GRID/2,335-buildmenu*70,white,text->tiny);
    }
    if(tl->regeneration(t)>0){
      snprintf(msg,80,"Regeneration: %i",(int) (tl->regeneration(t)*FPS/tl->bs[t.type]));
      text->drawtext_c(msg,surface,re.x+GRID/2,350-buildmenu*70,white,text->tiny);
    } else if(tl->regeneration(t)<0){
      snprintf(msg,80,"Energy production: %i",(int) (-tl->regeneration(t)*FPS/tl->bs[t.type]));
      text->drawtext_c(msg,surface,re.x+GRID/2,350-buildmenu*70,white,text->tiny);
    }
    if (tl->boosting(t)) {
      snprintf(msg,80,"Boost: %i%%",(int)(100*tl->boosting(t)));
      text->drawtext_c(msg,surface,re.x+GRID/2,350-buildmenu*70,white,text->tiny);
    }
    if (tl->slowing(t)) {
      snprintf(msg,80,"Slow: %i%%",(int)(100*(tl->slowing(t)-1)));
      text->drawtext_c(msg,surface,re.x+GRID/2,350-buildmenu*70,white,text->tiny);
    }
   if (!buildmenu) {
    switch(t.mode) {
	case 0: snprintf(msg,80,"Mode 1: normal"); break;
	case 1: snprintf(msg,80,"Mode 2: bigger range"); break;
	case 2: snprintf(msg,80,"Mode 3: weakest 1st"); break;
	case 3: snprintf(msg,80,"Mode 4: strongest 1st"); break;
	case 4: snprintf(msg,80,"Mode 5: fastest 1st"); break;
	case 5: snprintf(msg,80,"Mode 6: aggressive 1st"); break;
	case 6: snprintf(msg,80,"Mode 7: multi-attack"); break;
	default: snprintf(msg,80,"Mode: unknown");
    }
    text->drawtext_c(msg,surface,re.x+GRID/2,380,white,text->tiny);
    SDL_Rect rf;
    rf.y=4;
    rf.x=GRID*t.mode+4;
    rf.w=24;
    rf.h=18;
    SDL_Rect rg;
    rg.x=708;
    rg.y=398;
    SDL_BlitSurface(icons,&rf,surface,&rg);

   }
  }
  {
    UIButton b[16];
    int n = info_buttons(b);
    for (int i=0; i<n; i++) ui_draw_button(surface,text,b[i]);
  }

  re.y=0;
  re.h=SCREENHEIGHT;
  re.w=INFOWIDTH;
  re.x=SCREENWIDTH-INFOWIDTH;
  SDL_BlitSurface(surface,&re,infocache,&re);
  tinfo_changed=false;
}
const int rounded_edge[12] = {12,9,7,6,5,4,3,2,2,1,1};
inline void Game::draw_rounded_thing(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text, int ttl, int ttr, int tbl, int tbr) {
  if (re->x < -GRID) return;
  if (levelnb>0 && re->x > SCREENWIDTH-INFOWIDTH) return;
  if (re->y < -GRID) return;
  if (re->y > SCREENHEIGHT) return;

  bool topcurves=true;
  bool bottomcurves=true;
  if (ttl==t.type && ttr==t.type) topcurves=false;
  if (tbl==t.type && tbr==t.type) bottomcurves=false;
  if (!topcurves && !bottomcurves) {draw_thing(re,surface,t,text); return;}
  SDL_Rect tre;
  if (t.type < 32 || t.type > 127) return; // should not happen
  tre.x = GRID*(t.type % 8);
  tre.y = GRID*(t.type/8 - 4);
  tre.w = GRID;
  tre.h = 1;
  SDL_Rect sre = *re;
//  SDL_BlitSurface(tiles,&tre,surface,re);
  if (topcurves) {
   for (int y=0; y<12; y++) {
    if (ttl != ' ') {
     tre.x = GRID*(ttl % 8);
     tre.y = GRID*(ttl/8 - 4) + y;
     tre.w = rounded_edge[y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x + rounded_edge[y];
    if (t.type != ' ') {
     tre.x = GRID*(t.type % 8) + rounded_edge[y];
     tre.y = GRID*(t.type/8 - 4) + y;
     tre.w = GRID - 2*rounded_edge[y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x + GRID - rounded_edge[y];
    if (ttr != ' ') {
     tre.x = GRID*(ttr % 8) + GRID - rounded_edge[y];
     tre.y = GRID*(ttr/8 - 4) + y;
     tre.w = rounded_edge[y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x;
    sre.y++;
   }
   tre.x = GRID*(t.type % 8);
   tre.y = GRID*(t.type/8 - 4)+12;
   tre.w = GRID;
   tre.h = 8;
   SDL_BlitSurface(tiles,&tre,surface,&sre);
  } else if (t.type != ' ') {
   tre.x = GRID*(t.type % 8);
   tre.y = GRID*(t.type/8 - 4);
   tre.w = GRID;
   tre.h = 20;
   SDL_BlitSurface(tiles,&tre,surface,&sre);
  }
  sre.x = re->x;
  sre.y = re->y + 20;
  if (bottomcurves) {
   tre.h = 1;
   for (int y=20; y<32; y++) {
    if (tbl != ' ') {
     tre.x = GRID*(tbl % 8);
     tre.y = GRID*(tbl/8 - 4) + y;
     tre.w = rounded_edge[31-y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x + rounded_edge[31-y];
    if (t.type != ' ') {
     tre.x = GRID*(t.type % 8) + rounded_edge[31-y];
     tre.y = GRID*(t.type/8 - 4) + y;
     tre.w = GRID - 2*rounded_edge[31-y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x + GRID - rounded_edge[31-y];
    if (tbr != ' ') {
     tre.x = GRID*(tbr % 8) + GRID - rounded_edge[31-y];
     tre.y = GRID*(tbr/8 - 4) + y;
     tre.w = rounded_edge[31-y];
     SDL_BlitSurface(tiles,&tre,surface,&sre);
    }
    sre.x = re->x;
    sre.y++;
   }
  } else if (t.type != ' ') {
   tre.x = GRID*(t.type % 8);
   tre.y = GRID*(t.type/8 - 4)+20;
   tre.w = GRID;
   tre.h = 12;
   SDL_BlitSurface(tiles,&tre,surface,&sre);
  }
  draw_thing_annotations(re,surface,t,text);
}
inline void Game::draw_thing_annotations(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text) {
  if (t.type == '*') {
        char msg[8];
        snprintf(msg,8,"%i",t.hp);
        text->drawtext_cc(msg,surface,re->x+GRID/2,re->y+GRID/2,white,text->big);
  }
  if (t.type == 'E' && design) {
        char msg[8];
        snprintf(msg,8,"%i",t.hp);
        text->drawtext_cc(msg,surface,re->x+GRID/2+5,re->y+GRID/2+5,white,text->small);
  }
  if (t.targettype > 0) {
        SDL_Rect ere = *re;
        ere.w = ere.h = GRID/2;
        int oldclock=clock;
        clock=0;
        Uint32 oldmrandnb = mrandnb;
        mrandnb=1;
	draw_enemy(&ere,surface,el->enemy[t.targettype]);
	clock=oldclock;
	mrandnb=oldmrandnb;
  }
  if (design && show_paths) {
   char msg[20];
   snprintf(msg,20,"%.0f",t.mdmg);
   text->drawtext_cc(msg,surface,re->x+GRID/2,re->y+GRID/2,white,text->tiny);
  }
}
inline void Game::draw_thing(SDL_Rect *re, SDL_Surface *surface, const Thing &t, Text *text) {
  SDL_Rect tre;
  if (t.type < 32 || t.type > 127) return; // should not happen
  if (t.type == ' ') {
   draw_thing_annotations(re,surface,t,text);
   return; // empty spaces are always fully transparent
  }
  tre.x = GRID*(t.type % 8);
  tre.y = GRID*(t.type/8 - 4);
  tre.w = tre.h = GRID;
  if (SDL_BlitSurface(tiles,&tre,surface,re)) throw Exiter("meh");
  draw_thing_annotations(re,surface,t,text);
}
void Game::draw_nubselection(SDL_Surface *surface) {
    if (show_nub>0) {
      filledCircleRGBA(surface,level->x+GRID*fsc+otre.x,level->y+GRID*fsr+otre.y,5,255,255,255,200);
      show_nub--;
    }
}
void Game::draw_selection(SDL_Rect &re, SDL_Surface *surface) {
    if (buildpos) {
	Thing t;
	t.type = buildwhat[buildsel];
	draw_thing(&re,surface,t,NULL);
	if (!design && !canbuild()) {
	    boxRGBA(surface,re.x+re.w,re.y,re.x,re.y+re.h,250,0,0,180);
	} else {
	    boxRGBA(surface,re.x+re.w,re.y,re.x,re.y+re.h,250,250,250,100);
	}
    }
    re.x -= 2;
    re.y -= 2;
    re.w += 4;
    re.h += 4;
    if (detail>0)
    roundedBoxRGBA(surface,re.x+re.w,re.y-1,re.x-1,re.y+re.h,8,250,250,200,100-10*show_nub);
    roundedRectangleRGBA(surface,re.x+re.w-1,re.y,re.x,re.y+re.h-1,8,255,255,0,150-10*show_nub);
//    for (int i=0; i<25; i+=1)
//      filledCircleRGBA(surface,re.x+re.w/2,re.y+re.h/2,25-i,255,255,255,8);

//      filledCircleRGBA(surface,re.x+re.w/2,re.y+re.h/2,20,250,250,200,100);
//    roundedRectangleRGBA(surface,re.x+re.w,re.y,re.x,re.y+re.h,8,255,255,0,150);
    if (modechanged>0) {
        int m=level->m(sr,sc).mode;
        re.y -= 22;
        re.x += 22;
        re.w = re.h = GRID;
        SDL_Rect rf = re;
        rf.y=0;
        rf.x=GRID*m;
        SDL_BlitSurface(icons,&rf,surface,&re);
        modechanged--;
    }
}

#define BOOST -1
#define HEAL -2
#define BERSERKER -3
#define CANCER -4
void Game::draw_effect(SDL_Surface *surface, const Effect &e) {
  int x1=e.x1+otre.x;
  int y1=e.y1+otre.y;
  int x2=e.x2+otre.x;
  int y2=e.y2+otre.y;
  if (x1>x2) {  // thickLineRGBA seems to have a bug
        x1=e.x2+otre.x;
        y1=e.y2+otre.y;
        x2=e.x1+otre.x;
        y2=e.y1+otre.y;
  }
  int bx=e.x2+otre.x;
  int by=e.y2+otre.y;
  if (e.bs > 1) {
        bx = (e.x2*(e.clock%(e.bs))+e.x1*((e.bs-1)-(e.clock%(e.bs))))/(e.bs-1)+otre.x;
        by = (e.y2*(e.clock%(e.bs))+e.y1*((e.bs-1)-(e.clock%(e.bs))))/(e.bs-1)+otre.y;
  }
  switch(e.type) {
     case 'O':
     case 'S':
     case 'K':
     case 'T':
     case 'B':
//        thickLineRGBA(surface,x1,y1,x2,y2,2,55+50*(clock%5),50*(clock%5),20*(clock%5),100+(10*clock%16));
//        filledCircleRGBA(surface,e.x2,e.y2,5+(e.size-5)*(clock%5)/4,250,200,0,60);
        filledCircleRGBA(surface,bx,by,e.size,250,250,0,250*(e.clock%(e.bs))/(e.bs-1));
        break;
     case 'U':
        filledCircleRGBA(surface,bx,by,e.size,250,150,50,55+200*(e.clock%(e.bs))/(e.bs-1));
        break;
     case 'V':
     case 'D':
        filledCircleRGBA(surface,bx,by,e.size,250,100,150,55+200*(e.clock%(e.bs))/(e.bs-1));
        break;
     case 'J':
        filledCircleRGBA(surface,bx,by,e.size,220,150,250,55+200*(e.clock%(e.bs))/(e.bs-1));
        break;
     case 'X':
        filledCircleRGBA(surface,bx,by,e.dmg,150,200,250,55+200*(e.clock%(e.bs))/(e.bs-1));
        break;
     case 'l':
     case 'm':
        filledCircleRGBA(surface,bx,by,3+sqrt(e.size)+abs(3-(e.clock%7)),0,200,250,55+200*(e.clock%(e.bs))/(e.bs-1));
        if (detail>2) filledCircleRGBA(surface,bx,by,1+sqrt(e.size),250,0,50,100);
        break;
     case 'b':
     case 'c':
        filledCircleRGBA(surface,bx,by,e.size+abs(3-(e.clock%7)),0,150,0,55+200*(e.clock%(e.bs))/(e.bs-1));
        if (detail>2) filledCircleRGBA(surface,bx,by,3+e.size,150,150,0,100);
        break;

     case 'y':
     case 'Y':
     case 'Z':
        filledCircleRGBA(surface,bx,by,e.size,250,50,100,55+200*(e.clock%(e.bs))/(e.bs-1));
        if (detail>2) filledCircleRGBA(surface,bx,by,1+e.size/3,250,200,50,100);
        break;
     case 'R':
     case 'Q':
     case 'H':
        if (detail>1) thickLineRGBA(surface,x1,y1,x2,y2,e.size,50*(clock%6),20*(clock%4),60*(clock%5),50+mrand()%200);
        else lineRGBA(surface,x1,y1,x2,y2,50*(clock%6),20*(clock%4),60*(clock%5),50+mrand()%200);
        filledCircleRGBA(surface,e.x2+otre.x,e.y2+otre.y,4,250,100,250,100+mrand()%150);
        break;
     case 'I':
     case 'C':
        if (detail>1) thickLineRGBA(surface,x1,y1,x2,y2,7,50*(clock%6),20*(clock%4),60*(clock%5),150+mrand()%100);
        else lineRGBA(surface,x1,y1,x2,y2,50*(clock%6),20*(clock%4),60*(clock%5),150+mrand()%100);
        filledCircleRGBA(surface,e.x2+otre.x,e.y2+otre.y,8,250,100,250,100+mrand()%150);
        break;
     case 'a':
     case 'A':
        if (detail>1) {thickLineRGBA(surface,x1,y1,x2,y2,6,250*(clock%2),80*(clock%4),200*(clock%2),100);
        thickLineRGBA(surface,x1,y1,x2,y2,2,250*(clock%2),220*(clock%2),200*(clock%2),200);
        } else lineRGBA(surface,x1,y1,x2,y2,250*(clock%2),220*(clock%2),200*(clock%2),200);
        filledCircleRGBA(surface,e.x2+otre.x,e.y2+otre.y,5+(e.size-5)*(clock%5)/4,250,0,0,200);
        break;

     case 'N':
     case 'M':
     case 'L':
        if (detail>1) thickLineRGBA(surface,x1,y1,x2,y2,8,250*(clock%2),220*(clock%4),80*(clock%2),100);
        thickLineRGBA(surface,x1,y1,x2,y2,2,250*(clock%2),250*(clock%2),200*(clock%2),200);
        filledCircleRGBA(surface,e.x2+otre.x,e.y2+otre.y,5+(sqrt(e.size))*(clock%5)/4,250,200,0,200);
        break;

     case 'P':  // poison
        filledCircleRGBA(surface,e.x2+(mrand()%11)-5+otre.x,e.y2+(mrand()%11)-5+otre.y,3+mrand()%20,20,150,0,100);
        break;
     case 'E': // normal enemy
        filledCircleRGBA(surface,bx,by,e.dmg,0,250,200,200);
        break;
     case BERSERKER: // berserker
        circleRGBA(surface,e.x1+otre.x,e.y1+otre.y,5+(e.size-5)*((clock)%21)/20,250,0,200,200);
        if (detail>2) filledCircleRGBA(surface,e.x1,e.y1,5+(e.size-5)*((clock)%21)/20,250,0,200-100*((clock)%21)/20,120-100*((clock)%21)/20);
        if (detail>1) filledCircleRGBA(surface,bx,by,e.dmg,250,0,200,255);
        break;
     case CANCER:
        filledCircleRGBA(surface,bx,by,8,mrand()%100,mrand()%100,0,255);
        if (detail>1) thickLineRGBA(surface,x1,y1,x2,y2,5,255,0,0,120);
        break;
     case HEAL:
        if (e.dmg<=0) {
          filledCircleRGBA(surface,bx,by,e.size,155+mrand()%100,255,155+mrand()%100,255);
          if (detail>1) thickLineRGBA(surface,x1,y1,x2,y2,e.size+2,0,255,0,80);
        } else {
          filledCircleRGBA(surface,bx,by,e.size,155+mrand()%100,155+mrand()%100,255,255);
          if (detail>1) thickLineRGBA(surface,x1,y1,x2,y2,e.size+2,200,200,255,80);
        }
        break;
     case BOOST:
//        filledCircleRGBA(surface,e.x2,e.y2,3+e.size,50,150,250,rand()%200);
//        thickLineRGBA(surface,x1,y1,x2,y2,e.size,50,200,250,50+rand()%100);
//        thickLineRGBA(surface,x1,y1,x2,y2,e.size+2,50,100,250,100);
        thickLineRGBA(surface,x1-otre.x,y1-otre.y,x2-otre.x,y2-otre.y,e.size,50,200,250,20+20*e.size);
//        filledCircleRGBA(surface,e.x2,e.y2,e.size+1,50,150,250,100);
        break;
     default:
        filledCircleRGBA(surface,bx,by,e.dmg,255,250,0,255);
        break;
  }
}

//         angle_from_dir[e.dr+2][e.dc+2];
// 0 = right, 90 = down
const int angle_from_dir[5][5] = {
//   dc= -2   -1  0   1  2
	{225, 240, 270,300,315}, // dr = -2
	{210, 225, 270,315,330}, // dr = -1
	{180, 180,  -1,  0,  0}, // dr = 0
	{150, 135,  90, 45, 30}, // dr = 1
	{135, 120,  90, 60, 45}  // dr = 2
};
const int pos_from_dir[5] = 
	{-1, -1,   0 ,  1,  1};

inline void Game::draw_enemy(SDL_Rect *re, SDL_Surface *surface, const Enemy &e) {
  if (el->sprite[e.type]) {
    if (e.type < 32 || e.type > 127) return; // should not happen
    SDL_Rect r;
    r.x = GRID*(e.type % 8);
    r.y = GRID*(e.type/8 - 4);
    r.w = r.h = GRID;
    SDL_BlitSurface(tiles,&r,surface,re);
    return;
  }
  if (e.maxhp <= 0) {
    SDL_FillRect(surface,re,SDL_MapRGB(surface->format,255,0,0));
    return;
  }
  // else: manual drawing
  SDL_Rect r = *re;
  int minsize = r.w - r.w*e.hp/e.maxhp;
  if (minsize%2) minsize--;
  if (minsize > r.w-8) minsize = r.w-8;
  r.x += minsize/2;
  r.y += minsize/2;
  r.w -= minsize;
  r.h -= minsize;
  switch(e.type) {
     case 'M':
        if (detail>0) {
         int ang=angle_from_dir[e.dr+2][e.dc+2];
         int angd=5*abs(((clock)%21)-10)+1;
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2+abs((clock%21)-10)/2,ang+angd,ang-angd,255,255,0,140+abs(((clock+10)%21)-10)*8);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2+abs((clock%21)-10)/2,ang+angd,ang+angd+20,255,100,0,255);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2+abs((clock%21)-10)/2,ang-angd-20,ang-angd,255,100,0,255);
        } else {
         boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,255,0,0,200);
         r.x += 3;
         r.y += 3;
         r.w -= 6;
         r.h -= 6;
         SDL_FillRect(surface,&r,SDL_MapRGB(surface->format,255,200,0));
         //boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,255,200,0,200);
        }
        break;
     case 'X':
        if (detail>0) {
         int ang=angle_from_dir[e.dr+2][e.dc+2];
         int angd=5*abs(((clock)%21)-10)+1;
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2+abs((clock%21)-10)/2,ang+angd,ang-angd,100,255,0,140+abs(((clock+10)%21)-10)*8);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2+abs((clock%21)-10)/2,ang+angd,ang+angd+20,100,255,0,255);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2+abs((clock%21)-10)/2,ang-angd-20,ang-angd,100,255,0,255);
         for(int i=0; i<r.w/2; i++) {
           filledCircleRGBA(surface,r.x+(mrand()%(r.w-4)+2),r.y+(mrand()%(r.h-4)+2),1+r.w/12,mrand()%200,155+mrand()%100,0,150);
         }
        } else {
         boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,0,255,0,200);
         r.x += 3;
         r.y += 3;
         r.w -= 6;
         r.h -= 6;
         SDL_FillRect(surface,&r,SDL_MapRGB(surface->format,200,255,100));
         //boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,255,200,0,200);
        }
        break;
     case 'B':
        if (detail>0) {
         int ang=angle_from_dir[e.dr+2][e.dc+2];
//         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,2+r.w/3+r.w*abs((clock%23)-11)/32,ang+angd,ang-angd,255,0,120,150);
         int angd2=8*abs(((clock)%11)-5)-20;
         if (ang == -1) {ang = (clock%72)*5 + abs((e.offset*10+1)-5*GRID);
        		 angd2 = 0; }
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2,200,0,90,200);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w,ang-15+angd2,ang+15+angd2,250-abs((clock%21)-10)*10,0,200,200);
         if (detail>1) {
          for(int i=0; i<r.w/2; i++) {
           filledCircleRGBA(surface,r.x+(mrand()%(r.w-4)+2),r.y+(mrand()%(r.h-4)+2),1+r.w/10,250,180,50,130+mrand()%70);
          }
         }
        } else {
         boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,255,100,200,100);
         r.x += 4;
         r.y += 4;
         r.w -= 8;
         r.h -= 8;
         if (detail>0) if (r.w>2) filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2,255,0,0,200);
         if (r.w>3) filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/3,255,255,155,255);
        }
        break;
     case 'S':
        if (detail>0) {
         int ang=angle_from_dir[e.dr+2][e.dc+2];
         int angd=5*abs((clock%17)-8)+1;
         int angd2=8*abs(((clock)%11)-5)-20;
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w*3/2,ang+165+angd2,ang+195+angd2,250-abs((clock%17)-8)*25,255,0,255);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2+abs((clock%17)-8)/2,ang+angd,ang-angd,250-abs((clock%17)-8)*25,255,0,255);
        } else {
         boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,255,100,0,200);
         r.x += 3;
         r.y += 3;
         r.w -= 6;
         r.h -= 6;
         SDL_FillRect(surface,&r,SDL_MapRGB(surface->format,200,255,50));
         //boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,200,255,50,255);
        }
        break;
     case 'Z':
        if (detail>0) {
         int ang=angle_from_dir[e.dr+2][e.dc+2];
         int angd=5*abs((clock%17)-8)+1;
         int angd2=8*abs(((clock)%11)-5)-20;
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w*3/2,ang+165+angd2,ang+195+angd2,0,250-abs((clock%17)-8)*20,0,200);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2+abs((clock%17)-8)/2,ang+angd,ang-angd,255,220-abs((clock%17)-8)*25,255,255);
         for(int i=0; i<r.w/2; i++) {
           filledCircleRGBA(surface,r.x+(mrand()%(r.w-4)+2),r.y+(mrand()%(r.h-4)+2),1+r.w/12,mrand()%100,155+mrand()%100,0,150);
         }
        } else {
         boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,0,150,0,200);
         r.x += 3;
         r.y += 3;
         r.w -= 6;
         r.h -= 6;
         SDL_FillRect(surface,&r,SDL_MapRGB(surface->format,50,255,50));
         //boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,200,255,50,255);
        }
        break;
     case 'N':
        if (detail>0) {
         int ang=angle_from_dir[e.dr+2][e.dc+2];
         int angd=5*abs(((clock)%27)-13)+1;
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,2+r.w/4+r.w*abs((clock%27)-13)/34,ang+angd,ang-angd,255,0,abs((clock%51)-25)*3+125,200+abs((clock%51)-25)*2);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,2+r.w/4+r.w*(5+abs((clock%27)-13))/34,ang+angd-10,ang+angd+20,200,0,abs((clock%51)-25)*3+125,255);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,2+r.w/4+r.w*(5+abs((clock%27)-13))/34,ang-angd-20,ang-angd+10,200,0,abs((clock%51)-25)*3+125,255);
        } else {
         boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,255,0,120,150);
         if (detail>0) while (r.w>6) {
          rectangleRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,250,150,0,255);
          r.x += 3;
          r.y += 3;
          r.w -= 6;
          r.h -= 6;
         }
        }
        break;
     case 'U':
	if (detail>1) {
         int ang=angle_from_dir[e.dr+2][e.dc+2];
         int angd2=10*abs(((clock)%17)-8)-40;
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/3+abs((clock%(1+r.w/2))-r.w/4),(r.x%7)*40,(r.y%6)*50,(r.x%5)*60,180);
         filledPieRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w,ang-15+angd2,ang+15+angd2,200,200,250-abs((clock%21)-10)*10,200);
         for(int i=0; i<r.w/2; i++) {
           filledCircleRGBA(surface,r.x+(mrand()%(r.w-4)+2),r.y+(mrand()%(r.h-4)+2),1+r.w/12,50+mrand()%200,mrand()%250,0,200);
         }
        } else {
         boxRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,(r.x%7)*40,(r.y%6)*50,(r.x%5)*60,180);
         if (detail>0) while (r.w>7) {
          r.x += 3;
          r.y += 3;
          r.w -= 6;
          r.h -= 6;
          rectangleRGBA(surface,r.x+r.w,r.y,r.x,r.y+r.h,mrand()%250,mrand()%200,mrand()%100,255);
         }
        }
        break;
     case 'o':
	if (detail>0) {
         int xp=pos_from_dir[e.dc+2];
         int yp=pos_from_dir[e.dr+2];
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,2+r.w/3+r.w*abs((clock%17)-8)/22,150,250,0,150);
         filledCircleRGBA(surface,r.x+r.w/2+xp*r.w/3,r.y+r.h/2+yp*r.w/3,2*r.w/5,50,250,250,150);
         r.w /= 2;
         r.h /= 2;
         filledCircleRGBA(surface,r.x+r.w+xp*r.w,r.y+r.h+yp*r.w,r.w/2,abs((clock%11)-5)*30,0,abs((clock%11)-5)*30+100,150);
        } else {
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2,150,250,0,150);
         r.w /= 2;
         r.h /= 2;
         if (detail>0) filledCircleRGBA(surface,r.x+r.w,r.y+r.h,r.w/2,50,0,250,150);
        }
        break;
     case 'O':
	if (detail>0) {
         int xp=pos_from_dir[e.dc+2];
         int yp=pos_from_dir[e.dr+2];
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,1+r.w/3+r.w*abs((clock%27)-13)/50,0,250,150,150);
         filledCircleRGBA(surface,r.x+r.w/2+xp*r.w/4,r.y+r.h/2+yp*r.w/4,r.w/3,0,abs((clock%51)-25)*6,250-abs((clock%51)-25)*3,150);
         r.w /= 2;
         r.h /= 2;
         filledCircleRGBA(surface,r.x+r.w+xp*abs((clock%(2*r.w+1))-r.w),r.y+r.h+yp*abs((clock%(2*r.w+1))-r.w),r.w/2,0,250-abs((clock%21)-10)*10,abs((clock%21)-10)*10+150,200);
        } else {
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2,50,200,0,150);
         r.w /= 2;
         r.h /= 2;
         if (detail>0) filledCircleRGBA(surface,r.x+r.w,r.y+r.h,r.w/2,0,50,250,150);
        }
        break;
     case 'C':
	if (detail>0) {
         int xp=pos_from_dir[e.dc+2];
         int yp=pos_from_dir[e.dr+2];
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w+sin(clock*0.2)*0.2*r.w,250,0,100,100);
         circleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w+sin(clock*0.2)*0.2*r.w,250,0,0,150);
         filledCircleRGBA(surface,r.x+r.w/2+xp*sin(clock*0.2)*0.1*r.w,r.y+r.h/2+yp*sin(clock*0.2)*0.1*r.w,2*r.w/5,50,50,0,150);
         r.w /= 2;
         r.h /= 2;
         filledCircleRGBA(surface,r.x+r.w+xp*(r.w+sin(clock*0.2)*0.2*r.w),r.y+r.h+yp*(r.w+sin(clock*0.2)*0.2*r.w),r.w/2,abs((clock%11)-5)*30,abs((clock%11)-5)*30+100,0,150);
        } else {
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2,250,0,100,150);
         r.w /= 2;
         r.h /= 2;
         if (detail>0) filledCircleRGBA(surface,r.x+r.w,r.y+r.h,r.w/2,50,250,0,150);
        }
        break;
     case 'Y':
	if (detail>0) {
         int xp=pos_from_dir[e.dc+2];
         int yp=pos_from_dir[e.dr+2];
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,2+r.w/3+r.w*abs((clock%17)-8)/22,0,255,50,150);
         filledCircleRGBA(surface,r.x+r.w/2+xp*r.w/3,r.y+r.h/2+yp*r.w/3,2*r.w/5,0,100,50,150);
         for(int i=0; i<r.w/2; i++) {
           filledCircleRGBA(surface,r.x+(mrand()%(r.w-4)+2),r.y+(mrand()%(r.h-4)+2),1+r.w/12,0,50+mrand()%200,mrand()%150,100);
         }
         r.w /= 2;
         r.h /= 2;
         filledCircleRGBA(surface,r.x+r.w+xp*r.w,r.y+r.h+yp*r.w,r.w/2,abs((clock%11)-5)*40,abs((clock%11)-5)*30+100,0,150);
        } else {
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2,0,255,50,150);
         r.w /= 2;
         r.h /= 2;
         if (detail>0) filledCircleRGBA(surface,r.x+r.w,r.y+r.h,r.w/2,0,100,50,150);
        }
        break;
     case 'f':
	if (detail>0) {
         int xp=pos_from_dir[e.dc+2];
         int yp=pos_from_dir[e.dr+2];
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/3+1+r.w*abs((clock%15)-7)/30,250,250,100,180);
         aalineRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.x+r.w/2+xp*(abs((clock%21)-10))*r.w/8,r.y+r.h/2+yp*(abs((clock%21)-10))*r.w/8,250,0,0,200);
         r.w /= 2;
         r.h /= 2;
         filledCircleRGBA(surface,r.x+r.w+xp*(abs((clock%21)-10))*r.w/4,r.y+r.h+yp*(abs((clock%21)-10))*r.w/4,1+r.w/3+r.w*abs((clock%27)-13)/50,250,0,20*(clock%11),255);
//         filledCircleRGBA(surface,r.x+r.w+xp*r.w/2,r.y+r.h+yp*r.w/2,1+r.w/3+r.w*abs((clock%27)-13)/30,250,250,20*(clock%13),20*(clock%13));
        } else {
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2,250,250,100,180);
         r.w /= 2;
         r.h /= 2;
         if (detail>0) filledCircleRGBA(surface,r.x+r.w,r.y+r.h,r.w/2,250,250,20*(clock%13),20*(clock%13));
        }
        break;
     case 'F':
	if (detail>0) {
         int xp=pos_from_dir[e.dc+2];
         int yp=pos_from_dir[e.dr+2];
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/3+1+r.w*abs((clock%23)-11)/40,250,120+10*(clock%13),50+10*(clock%13),180);
         int ea=abs((clock%19)-9)-2;
         int eb=abs((clock%23)-11);
         r.w /= 2;
         r.h /= 2;
         aalineRGBA(surface,r.x+r.w,r.y+r.h,r.x+r.w+2*xp*r.w*eb/10-yp*r.w*ea/5,r.y+r.h+2*yp*r.w*eb/10+xp*r.w*ea/5,0,250,20*(clock%13),200);
         aalineRGBA(surface,r.x+r.w,r.y+r.h,r.x+r.w+2*xp*r.w*eb/10+yp*r.w*ea/5,r.y+r.h+2*yp*r.w*eb/10-xp*r.w*ea/5,0,250,20*(clock%13),200);
         filledCircleRGBA(surface,r.x+r.w+2*xp*r.w*eb/10-yp*r.w*ea/5,r.y+r.h+2*yp*r.w*eb/10+xp*r.w*ea/5,1+r.w/3+r.w*abs((clock%27)-13)/30,250,250,20*(clock%13),20*(clock%13));
         filledCircleRGBA(surface,r.x+r.w+2*xp*r.w*eb/10+yp*r.w*ea/5,r.y+r.h+2*yp*r.w*eb/10-xp*r.w*ea/5,1+r.w/3+r.w*abs((clock%27)-13)/30,250,250,20*(clock%13),20*(clock%13));
        } else {
         filledCircleRGBA(surface,r.x+r.w/2,r.y+r.h/2,r.w/2-3+abs((clock%21)-10),250,120+10*(clock%13),50+10*(clock%13),180);
         r.w /= 2;
         r.h /= 2;
         if (detail>0) filledCircleRGBA(surface,r.x+r.w,r.y+r.h,r.w/2,250,0,20*(clock%11),20*(clock%11));
        }
        break;
     default:
        SDL_FillRect(surface,re,SDL_MapRGB(surface->format,255,0,255));
        break;
  }
}

void Game::draw_path(SDL_Surface *surface, int r, int c, bool mutated, bool swimmer, bool o, bool h) {
//    if (mutated) return;
    if (swimmer && !has_swimmers) return;
    if (o && !has_flyers) return;
    if (o && swimmer && !has_swimflyers) return;
    if (mutated && !has_mutated) return;
    if (mutated && swimmer && !has_mutatedswimmers) return;

    int newr=0, newc=0;
    int maxsteps = 1000;
    while(level->m(r,c).type != '*' && maxsteps-- > 0) {
//      if (maxsteps<100) throw Exiter("Path problem");
      if (o) {
	if (swimmer) {
	  newr = r + level->m(r,c).osdr;
	  newc = c + level->m(r,c).osdc;
	} else {
	  newr = r + level->m(r,c).odr;
	  newc = c + level->m(r,c).odc;
	}
      } else if (mutated) {
	if (swimmer) {
	  newr = r + level->m(r,c).msdr;
	  newc = c + level->m(r,c).msdc;
	} else {
	  newr = r + level->m(r,c).mdr;
	  newc = c + level->m(r,c).mdc;
	}
      } else {
	if (swimmer) {
	  newr = r + level->m(r,c).sdr;
	  newc = c + level->m(r,c).sdc;
	} else {
	  newr = r + level->m(r,c).dr;
	  newc = c + level->m(r,c).dc;
	}
      }
	int d = -1 + 2*swimmer + 4*o - 5*mutated;
	int x1 = level->x + GRID*c + GRID/2 + d;
	int y1 = level->y + GRID*r + GRID/2 + d;
	int x2 = level->x + GRID*newc + GRID/2 + d;
	int y2 = level->y + GRID*newr + GRID/2 + d;
	
	// path colors, should be factored out
		int cr=255; int cg=255; int cb=0; // bacteria: yellow
		if (swimmer) {cr = 0; cg = 180; cb = 255; } //viruses: greenish blue
		if (o && !swimmer) {cr = 255; cg = 180; cb = 0; } // berserker: orange/red
		if (o && swimmer) {cr = 100; cg = 255; cb = 180; } // flying virus: blueish green
		if (mutated && !swimmer) {cr = 100; cg = 200; cb = 0;} // mutated: foul green
		if (mutated && swimmer) {cr = 0; cg = 160; cb = 200;} // mutated virus: foul blue

	if (h) {cr /= 2; cg /= 2; cb /= 2; } // hypothetical (unit positioning)
	aalineRGBA(surface,x1,y1,x2,y2,cr,cg,cb,120+h*100);
	r = newr;
	c = newc;
    }
}


void Game::draw_unithelp(int *what, int opts, int &ypos, int xpos, int cost, SDL_Surface *surface, Text *text) {
    Thing dt;
    SDL_Rect re;
    re.w = re.h = GRID;
    int oy = ypos-5;
    char msg[80];
    for (int i=0; i<opts; i++) {
	re.x = xpos;
	re.y = ypos;
	dt.type = what[i];
	if (ypos > 10 && ypos < 400) {
	lineRGBA(surface,xpos-25,oy,xpos-25,(oy+2*ypos)/3,200,200,200,255);
	lineRGBA(surface,xpos-25,(oy+2*ypos)/3,xpos+5,ypos+5,200,200,200,255);
//	lineRGBA(surface,xpos-40+GRID,oy,xpos+5,ypos+5,200,200,200,255);
	draw_thing(&re,surface,dt,text);
	bool has_shortcut=false;
	for (int j=0; j<26; j++) {
	    if (shortcuts[j] == (char) dt.type) {
		SDL_Rect sre;
		sre.x = xpos+GRID+5;
		sre.y = ypos-5;
		SDL_BlitSurface(guihints[16+j],NULL,surface,&sre);
		has_shortcut=true;
//		snprintf(msg,80,"(%c)",(char) (j+'A'));
//		printf("shortcut for %s (%c)\n",tl->name[dt.type],(char) (j+'A'));
//		text->drawtext_c(msg,surface,re.x-20,ypos+4,white,text->small);
	    }
	}

	text->drawtext(tl->name[dt.type],surface,re.x+GRID+10+has_shortcut*GRID,ypos,white,text->small);
	char *dp = tl->desc[dt.type];
	for (unsigned int j=0; j<80; j++) {
	    if (dp[j]=='\t') {
		msg[j]=' ';
	    } else {
		msg[j]=dp[j];
	    }
	    if (dp[j]==0) break;
	}
	text->drawtext_r(msg,surface,390,ypos+20,white,text->tiny);
	snprintf(msg,80,"%i",this->cost(dt.type));
	text->drawtext_c(msg,surface,425,ypos+4,white,text->tiny);
	snprintf(msg,80,"(%i)",cost+this->cost(dt.type));
/*	if (totalcost(dt.type) != cost+this->cost(dt.type)) {
	    printf("Strange: total cost for unit %c (%s) is %i != %i\n",(char) dt.type, tl->name[dt.type], totalcost(dt.type), cost+this->cost(dt.type));
	}*/
	text->drawtext_c(msg,surface,425,ypos+18,grey,text->tiny);
	snprintf(msg,80,"%i",tl->maxhp(dt));
	text->drawtext_c(msg,surface,475,ypos+10,white,text->tiny);
	if (tl->range(dt))
         snprintf(msg,80,"%.2f",sqrt(tl->range(dt)));
        else
         snprintf(msg,80,"n/a");
	text->drawtext_c(msg,surface,525,ypos+10,white,text->tiny);
	if (tl->bs[dt.type]) {
	 if (tl->bs[dt.type] == 1)
          snprintf(msg,80,"instant");
	 else
          snprintf(msg,80,"%.1f",FPS*3.334/tl->bs[dt.type]);
        } else
         snprintf(msg,80,"n/a");
	text->drawtext_c(msg,surface,575,ypos+10,white,text->tiny);
        if(tl->dmg(dt)){
         snprintf(msg,80,"%i",(int)(tl->dmg(dt)*FPS));
	 if (tl->expfactor[dt.type]) {
	  text->drawtext_c(msg,surface,625,ypos+4,white,text->tiny);
          snprintf(msg,80,"+%.1f/kill", (tl->dmg(dt)*FPS*tl->expfactor[dt.type]));
	  text->drawtext_c(msg,surface,625,ypos+18,green,text->tiny);
         } else {
	 text->drawtext_c(msg,surface,625,ypos+10,white,text->tiny);
         }
        }
	if(tl->regen[dt.type]<0){
         snprintf(msg,80,"energy: %i",-tl->regen[dt.type]*FPS/tl->bs[dt.type]);
	 text->drawtext_c(msg,surface,625,ypos+10,green,text->tiny);
	}

	if(tl->healing(dt)){
         snprintf(msg,80,"%i",(int) (tl->healing(dt)*FPS));
	 text->drawtext_c(msg,surface,675,ypos+10+(tl->regen[dt.type]>0?-6:0),(tl->healing(dt)>0?white:red),text->tiny);
        }
	if(tl->regen[dt.type]>0){
         snprintf(msg,80,"self: %i",tl->regen[dt.type]*FPS/tl->bs[dt.type]);
	 text->drawtext_c(msg,surface,675,ypos+18,green,text->tiny);
	}
	if (tl->boosting(dt)) {
         snprintf(msg,80,"%i%%",(int)(100*tl->boosting(dt)));
	 text->drawtext_c(msg,surface,725,ypos+10,white,text->tiny);
	}
	if (tl->slowing(dt)) {
         snprintf(msg,80,"%i%%",(int)(100*(tl->slowing(dt)-1)));
	 text->drawtext_c(msg,surface,775,ypos+10,white,text->tiny);
	}
	lineRGBA(surface,200,ypos,800,ypos,150,150,150,255);
	}
	ypos += 34;
	if (tl->can_upgrade[dt.type]) {
	    draw_unithelp(tl->upgrade[dt.type],tl->upgradenb[dt.type],ypos,xpos+40,cost+this->cost(dt.type),surface,text);
	}
    }
}
void Game::draw_helpscreen(SDL_Surface *surface, Text *text) {
//    text->drawtext_c("Help",surface,700,410,grey,text->huge);
    int HX = 100;
    int HY = 440;
    roundedBoxRGBA(surface,HX,HY,HX+480,HY+43,5,170,200,170,60);
    roundedBoxRGBA(surface,HX+10+150*helpscreen,HY-8,HX+170+150*helpscreen,HY+42,5,170,200,170,255);
    text->drawtext_c("Enemies",surface,HX+90,HY, (helpscreen!=0?grey:black),text->big);
    text->drawtext_c("Units",surface,HX+240,HY,   (helpscreen!=1?grey:black),text->big);
    text->drawtext_c("Controls",surface,HX+390,HY,(helpscreen!=2?grey:black),text->big);
//    lineRGBA(surface,225,440,225,480,0,0,0,255);
//    lineRGBA(surface,375,440,375,480,0,0,0,255);
    ui_draw_button(surface,text,ui_button(676,438,794,476,K1_ESCAPE,"Back"));

    if (helpscreen == 1) {
	buildwhat = tl->ib;
	buildopts = tl->ibs;
	int yp = 20+fsr*34;
	int ypos = 0;
	text->drawtext_c("Cost",surface,425,ypos,white,text->tiny);
	text->drawtext_c("HP",surface,475,ypos,white,text->tiny);
	text->drawtext_c("Range",surface,525,ypos,white,text->tiny);
	text->drawtext_c("Speed",surface,575,ypos,white,text->tiny);
	text->drawtext_c("Dmg",surface,625,ypos,white,text->tiny);
	text->drawtext_c("Healing",surface,675,ypos,white,text->tiny);
	text->drawtext_c("Boost",surface,725,ypos,white,text->tiny);
	text->drawtext_c("Slow",surface,775,ypos,white,text->tiny);
	for (int i=1; i<9; i++)
	  lineRGBA(surface,350+i*50,0,350+i*50,400,100,100,100,255);
//	lineRGBA(surface,300,ypos+15,800,ypos+15,150,150,150,255);
	int yp0=yp;
	draw_unithelp(buildwhat, buildopts, yp, 5, 0, surface, text);
	int yp1=yp;
        roundedBoxRGBA(surface,788,20,794,460,3,170,200,170,60);
        roundedBoxRGBA(surface,784,20+440*(10-yp0)/(yp1-yp0),799,20+440*(400-yp0)/(yp1-yp0),4,170,200,170,120);
	
    } else if (helpscreen == 2) {
        // the original showed the Pandora buttons here (data/controls.png)
        static const SDL_Color head = {170,200,170};
        static const char *mouse[][2] = {
          {"Tap a tile", "select it"},
          {"Tap it again", "build or upgrade"},
          {"Tap a unit in the list", "show its info"},
          {"Tap it again, or Build", "build it"},
          {"Heal, Destroy", "in the side panel"},
          {"Arrows next to the mode", "change unit mode"},
          {"Aim (target symbol)", "then tap the map"},
          {"Top right buttons", "pause, speed, help, menu"},
          {"Right click", "cancel"},
        };
        static const char *keys[][2] = {
          {"Arrow keys", "move selection"},
          {"Enter or End", "build / upgrade"},
          {"Home", "cancel"},
          {"Page Up / Page Down", "heal / destroy"},
          {"Right Shift / Ctrl", "change unit mode"},
          {"Backspace", "center target area"},
          {"a to z", "build shortcuts *"},
          {"Space", "show/hide paths"},
          {"Shift, 1-9, comma, period", "game speed"},
          {"0 or Alt", "pause"},
          {"Esc or Ctrl / F1", "menu / help"},
        };
        boxRGBA(surface,0,0,SCREENWIDTH,425,0,0,0,150);
        text->drawtext("Mouse / touch",surface,20,8,head,text->big);
        for (unsigned int i=0; i<sizeof(mouse)/sizeof(mouse[0]); i++) {
          text->drawtext(mouse[i][0],surface,20,52+i*36,white,text->small);
          text->drawtext(mouse[i][1],surface,40,52+i*36+18,grey,text->tiny);
        }
        lineRGBA(surface,300,10,300,415,170,200,170,120);
        text->drawtext("Keyboard",surface,320,8,head,text->big);
        for (unsigned int i=0; i<sizeof(keys)/sizeof(keys[0]); i++) {
          text->drawtext(keys[i][0],surface,320,52+i*30,white,text->small);
          text->drawtext(keys[i][1],surface,570,54+i*30,grey,text->small);
        }
        text->drawtext("* press a letter on a unit to assign it, on an empty tile to build it",surface,320,396,grey,text->tiny);
    }
}
void Game::draw_base(SDL_Surface *surface, Text *text) {
        redraw_base = false;
        if (basebg) {
//            printf("SDL_BlitSurface()\n");
	    if (!surface) throw Exiter("no surface?");
            int bres=SDL_BlitSurface(basebg,NULL,surface,NULL);
            if (bres) {
             printf("SDL_BlitSurface() returned %i\n",bres);
             throw Exiter("strange");
            }
        } else {
            SDL_FillRect(surface,NULL,SDL_MapRGB(surface->format,0,0,0));
        }
        SDL_Rect re;
        if (levelnb == -1 ) {
	    draw_helpscreen(surface,text);
	    if (helpscreen != 0) return;
        }
        if (levelnb > 0) {
	re.x = 0;
	re.y = 0;
	re.w = SCREENWIDTH-INFOWIDTH;
	re.h = SCREENHEIGHT;
        SDL_SetClipRect(surface,&re);
        re.x = level->x-1;
        re.y = level->y-1;
        re.w = level->w+1;
        re.h = level->h+1;
        //SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,50,50,100));
        boxRGBA(surface,re.x+re.w-1,re.y+1,re.x+1,re.y+re.h-1,255,255,255,32);
        rectangleRGBA(surface,re.x+re.w,re.y,re.x,re.y+re.h,255,255,200,80);
        rectangleRGBA(surface,re.x+re.w+1,re.y-1,re.x-1,re.y+re.h+1,255,255,200,180);
        for (int i=2; i<12; i++)
          rectangleRGBA(surface,re.x+re.w+i,re.y-i,re.x-i,re.y+re.h+i,0,0,0,120-10*i);
        }
//        if (levelnb > 0) {
//            text->drawtext_cc(level->title,surface,320,240,black,text->huge);
//        }
        re.w = GRID;
        re.h = GRID;

        for(int r=0; r<level->rows; r++) {
          for(int c=0; c<level->cols; c++) {
            re.x = level->x+c*GRID;
            re.y = level->y+r*GRID;
            int tt=level->m(r,c).type;
            if (tl->istower[tt]) {
            	level->m(r,c).type=level->m(r,c).origtype;
            }
            if (detail<2) draw_thing(&re,surface,level->m(r,c),text);
            else {
            // rounded corner tile blitting
        	int ttl, ttr, tbl, tbr;
        	ttl = ttr = tbl = tbr = level->m(r,c).type;
                if (r>0 && c>0 && level->m(r,c).origtype != level->m(r-1,c).origtype
                               && level->m(r,c).origtype != level->m(r,c-1).origtype
                               && (level->m(r,c).origtype == ' ' ||
                                  level->m(r,c).origtype != level->m(r-1,c-1).origtype)) {
                    if (level->m(r-1,c).origtype == level->m(r,c-1).origtype)
                	ttl = level->m(r-1,c).origtype;
/*                	// XY
                	// XZ  if X>Y Z.tl=Y
            	    else if (level->m(r-1,c-1).origtype == level->m(r,c-1).origtype
            	          && level->m(r-1,c-1).origtype > level->m(r-1,c).origtype)
            		ttl = level->m(r-1,c).origtype;
                	// XX
                	// YZ  if X>Y Z.tl=Y
            	    else if (level->m(r-1,c-1).origtype == level->m(r-1,c).origtype
            	          && level->m(r-1,c-1).origtype > level->m(r,c-1).origtype)
            		ttl = level->m(r,c-1).origtype;*/
                }
                if (r>0 && c<level->cols-1 && level->m(r,c).origtype != level->m(r-1,c).origtype
                               && level->m(r,c).origtype != level->m(r,c+1).origtype
                               && (level->m(r,c).origtype == ' ' ||
                                   level->m(r,c).origtype != level->m(r-1,c+1).origtype)) {
                    if (level->m(r-1,c).origtype == level->m(r,c+1).origtype)
                	ttr = level->m(r-1,c).origtype;
/*                	// YX
                	// ZX  if X>Y Z.tr=Y
            	    else if (level->m(r-1,c+1).origtype == level->m(r,c+1).origtype
            	          && level->m(r-1,c+1).origtype > level->m(r-1,c).origtype)
            		ttr = level->m(r-1,c).origtype;
                	// XX
                	// YZ  if X>Y Z.tl=Y
            	    else if (level->m(r-1,c+1).origtype == level->m(r-1,c).origtype
            	          && level->m(r-1,c+1).origtype <= level->m(r,c).origtype)
            		ttr = level->m(r,c+1).origtype;*/
                }
                if (r<level->rows-1 && c>0 && level->m(r,c).origtype != level->m(r+1,c).origtype
                               && level->m(r,c).origtype != level->m(r,c-1).origtype
                               && (level->m(r,c).origtype == ' ' ||
                                level->m(r,c).origtype != level->m(r+1,c-1).origtype)) {
                    if (level->m(r+1,c).origtype == level->m(r,c-1).origtype)
                	tbl = level->m(r+1,c).origtype;
                	// XY
                	// XZ  if X>Y Z.tl=Y
/*            	    else if (level->m(r+1,c-1).origtype == level->m(r,c-1).origtype
            	          && level->m(r+1,c-1).origtype < level->m(r,c).origtype)
            		tbl = level->m(r+1,c).origtype;
            		// YZ
            		// XX if X>Y Z.bl=Y
            	    else if (level->m(r+1,c-1).origtype == level->m(r+1,c).origtype
            	          && level->m(r+1,c-1).origtype > level->m(r,c-1).origtype)
            		tbl = level->m(r,c-1).origtype;*/
                }
                if (r<level->rows-1 && c<level->cols-1 && level->m(r,c).origtype != level->m(r+1,c).origtype
                               && level->m(r,c).origtype != level->m(r,c+1).origtype
                               && (level->m(r,c).origtype == ' ' ||
                                level->m(r,c).origtype != level->m(r+1,c+1).origtype)) {
                    if (level->m(r+1,c).origtype == level->m(r,c+1).origtype)
                	tbr = level->m(r+1,c).origtype;
/*                	// YX
                	// ZX  if X>Y Z.tr=Y
            	    else if (level->m(r+1,c+1).origtype == level->m(r,c+1).origtype
            	          && level->m(r+1,c+1).origtype < level->m(r,c).origtype)
            		tbr = level->m(r+1,c).origtype;
            		// YZ
            		// XX if X>Y Z.bl=Y
            	    else if (level->m(r+1,c+1).origtype == level->m(r+1,c).origtype
            	          && level->m(r+1,c+1).origtype < level->m(r,c).origtype)
            		tbr = level->m(r,c+1).origtype;*/
                }
        	draw_rounded_thing(&re,surface,level->m(r,c),text, ttl, ttr, tbl, tbr);
            }
            if (tl->istower[tt]) {
        	level->m(r,c).type=tt;
        	draw_thing(&re,surface,level->m(r,c),text);
            }

          }
        }

        if (levelnb > 0) {
          if (show_paths) {
           used_nonrt = true;
           for (int i=0; i<level->nb_e_locs; i++) {
            draw_path(surface,level->e_initr[i],level->e_initc[i],0,1,1,0);
            draw_path(surface,level->e_initr[i],level->e_initc[i],0,0,1,0);
            draw_path(surface,level->e_initr[i],level->e_initc[i],0,1,0,0);
            draw_path(surface,level->e_initr[i],level->e_initc[i],0,0,0,0);
            draw_path(surface,level->e_initr[i],level->e_initc[i],1,1,0,0);
            draw_path(surface,level->e_initr[i],level->e_initc[i],1,0,0,0);
           }
           if (buildmenu && canbuild()) {
//             printf("blah\n");
             int ot=level->m(sr,sc).type;
             int origt=level->m(sr,sc).origtype;
             level->m(sr,sc).type=buildwhat[buildsel];
             if (buildwhat[buildsel] == '*' || buildwhat[buildsel] == 'E') {
                level->initpaths(tl);
             }
             level->m(sr,sc).hp=1;
             level->compute_paths(tl);
             for (int i=0; i<level->nb_e_locs; i++) {
              draw_path(surface,level->e_initr[i],level->e_initc[i],0,1,0,1);
              draw_path(surface,level->e_initr[i],level->e_initc[i],0,0,0,1);
             }
             level->m(sr,sc).type=ot;
             level->m(sr,sc).origtype=origt;
             level->compute_paths(tl);
             if (buildwhat[buildsel] == '*' || buildwhat[buildsel] == 'E') {
                level->initpaths(tl);
             }
//             printf("ok\n");
           }
          }
        }
        if (levelnb>0) SDL_SetClipRect(surface,NULL);
	if (design && level->nb_dests == 0) {
	    text->drawtext_c("Warning: no targets!",surface,320,460,white,text->small);
	} else if (design && level->nb_e_locs == 0) {
	    text->drawtext_c("Warning: no microbe spawns!",surface,320,460,white,text->small);
        } else if (design && unreachables(false)) {
	    text->drawtext_c("Warning: some microbe spawns have no reachable targets!",surface,320,460,white,text->small);
        }
        draw_baseinfo(surface,text);
}
void Game::draw_baseinfo(SDL_Surface *surface, Text *text) {
    if (levelnb == -1) {
        int x=230;
        int y=0;
        char specs[80];
        for (unsigned int i=0; i<enemy.size(); i++) {
	    if (i>0 && GRID*enemy[i].r == y) continue;
	    y = GRID*enemy[i].r;
	    text->drawtext(el->name[enemy[i].type],surface,x,y-2,white,text->small);
	    text->drawtext(el->desc[enemy[i].type],surface,x+30,y+GRID/2+2,white,text->tiny);
	    snprintf(specs,80,"HP: %i   Speed: %i mm/h   Gives: %i energy",enemy[i].hp,(int)(enemy[i].speed*GRID),enemy[i].bonus);
	    text->drawtext(specs,surface,x+200,y+2,white,text->tiny);
	    if (enemy[i].aggressive) {
	       snprintf(specs,80,"Damage: %i/second    Range: %.2f",enemy[i].aggressive*FPS,sqrt(enemy[i].range));
	       text->drawtext(specs,surface,x+300,y+GRID/2+2,white,text->tiny);
	    }
	    if (i>0) lineRGBA(surface,x-10,y,760,y,255,255,255,100);
        }
    } else if (design) {
        SDL_Rect re;
        re.x = 640;
        re.y = 0;
        re.w = 160;
        re.h = 80;
        SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,0,0,0));
        text->drawtext_c("Level",surface,720,10,white,text->big);
        text->drawtext_c("Editor",surface,720,40,white,text->big);
    } else if (levelnb > 0) {
        SDL_Rect re;
        re.x = 640;
        re.y = 0;
        re.w = 160;
        re.h = 84;
        SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,0,0,0));
        char msg[80];
        re.x = 650;
        re.y = 31;
        re.h = 21;
        re.w = 140;
        SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,100,0,0));
        re.w = 140*(currwave*level->sizewave+currenemy-enemy.size())/(level->numwaves*level->sizewave);
        SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,200,re.w,0));
        snprintf(msg,80,"Energy: %i",gold);
        text->drawtext_c(msg,surface,720,10,white,text->small);
        if (currwave < level->numwaves)
          snprintf(msg,80,"Epidemic: %i/%i",currwave+1,level->numwaves);
        else {
          if (enemy.size() > 1)
            snprintf(msg,80,"%i microbes left",enemy.size());
          else if (enemy.size() == 1)
            snprintf(msg,80,"Last microbe");
          else
            snprintf(msg,80,"Level completed");
        }
        text->drawtext_c(msg,surface,720,30,white,text->small);
        if (paused && !realtime) used_nonrt = true;
        UIButton b[8];
        int n = top_buttons(b);
        for (int i=0; i<n; i++) ui_draw_button(surface,text,b[i]);
        redraw_baseinfo = false;
        tinfo_changed=true;
    }
}
inline void Game::draw_hpbar(SDL_Surface *surface, const Thing &t) {
    int m=tl->maxhp(t);
    if (t.hp < m) {
	int barwidth = m/100;
	SDL_Rect re;
	re.h = 4;
	while (barwidth>30) {re.h +=2; barwidth /= 2;}
	re.x = t.c*GRID + level->x + GRID/2 - barwidth/2 + otre.x;
	re.y = t.r*GRID + level->y + otre.y;
	re.w = barwidth+2;
        boxRGBA(surface,re.x+re.w,re.y,re.x,re.y+re.h,255-255*t.hp/m,0,0,200);
        re.x++; re.y++; re.h -= 2;
        re.w = barwidth*t.hp/m;
        boxRGBA(surface,re.x+re.w,re.y,re.x,re.y+re.h,255-255*t.hp/m,255,0,255);
        if (t.hp < m/4) {
	    aacircleRGBA(surface,level->x+otre.x+t.c*GRID+GRID/2,level->y+otre.y+t.r*GRID+GRID/2,1*GRID,255,100*(clock%3),0,200);
	    aacircleRGBA(surface,level->x+otre.x+t.c*GRID+GRID/2,level->y+otre.y+t.r*GRID+GRID/2,1*GRID-3,255*(clock%2),120*(clock%3),0,200);
        }
    }
    if (t.building>0 && tl->istower[t.type]) {
     filledPieRGBA(surface,level->x + otre.x + t.c*GRID+GRID/2, level->y + otre.y + t.r*GRID+GRID/2,GRID/2+3,0,
                   t.building*359/tl->buildingtime[t.type],
                   0,0,100,220);
    }
}
#define EEDITOR_SPACING 10
void Game::draw_eeditor(SDL_Surface *surface, Text *text) {
    SDL_FillRect(surface,NULL,SDL_MapRGB(surface->format,0,0,0));
    const int rows = SCREENHEIGHT/GRID;
    const int cols = SCREENWIDTH/GRID - 4;
    int mr = level->numwaves;
    int mc = level->sizewave;
    int br = (sr<rows/2?0:sr-rows/2);
    int bc = (sc<cols?0:sc-cols);
    SDL_Rect re;
    // draw cursor
	      re.w = SCREENWIDTH;
	      re.h = GRID + EEDITOR_SPACING;
	      re.x = 0;
	      re.y = GRID*(sr-br) - EEDITOR_SPACING/2;
	      SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,80,80,80));
	      re.w = re.h = GRID + EEDITOR_SPACING;
	      re.x = 2*GRID + GRID*(sc-bc);
	      SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,250,250,200));
	      re.w -= 2;
	      re.h -= 2;
	      re.x += 1;
	      re.y += 1;
	      SDL_FillRect(surface,&re,SDL_MapRGB(surface->format,150,150,150));
    re.w = re.h = (GRID-EEDITOR_SPACING);
    Enemy ce;
    char msg[30];
    for (int r=0; r<rows; r++) {
//	printf("drawing row %i (%i/%i)\n",r,r+br,mr);
	if (r+br>=mr) break;
	re.y = GRID*r + EEDITOR_SPACING/2;
        snprintf(msg,30,"%i",r+br+1);
        text->drawtext_cc(msg,surface,GRID/2,re.y+GRID/2-12,white,text->small);
        if (level->wavesource[r+br] == 0)
	    snprintf(msg,30,"default");
	else if (level->wavesource[r+br] == -1)
	    snprintf(msg,30,"predictable");
	else if (level->wavesource[r+br] == -2)
	    snprintf(msg,30,"random");
	else
	    snprintf(msg,30,"infection %i",level->wavesource[r+br]);
        text->drawtext_r(msg,surface,GRID*2,re.y+GRID/2-6,white,text->tiny);

	bool nothingleft=false;
	for (int ii=(r+br)*mc; ii<(r+br)*mc+bc; ii++)
	    if (level->wave[ii].type == '*') nothingleft=true;
	if (!nothingleft)
	  for (int c=0; c<=cols; c++) {
//	    printf("drawing col %i (of %i)\n",c,mc);
	    ce = level->wave[(r+br)*mc+c+bc];
	    re.x = GRID*2 + EEDITOR_SPACING + GRID*c;
	    if (c+bc>=mc || ce.type == '*') {
		text->drawtext_cc("END",surface,re.x+re.w/2,re.y+re.h/2,white,text->small);
		break;
	    }
	    if (ce.type == '-') {
		text->drawtext_cc("---",surface,re.x+re.w/2,re.y+re.h/2,white,text->small);
		continue;
	    }
	    ce.dr = 0;
	    ce.dc = -1;
	    if (r+br==sr) {
	      ce.dr = -1; ce.dc = 0;
	    }
	    ce.init(0,0);
	    el->init(ce);
//	    ce.hp *= 0.8;
	    draw_enemy(&re,surface,ce);
	  }
    }
}
void Game::draw_board(SDL_Surface *surface, Text *text) {
	if (eedit) {
	    draw_eeditor(surface, text);
	    return;
	}
	bool predraw_base = redraw_base;
        SDL_Rect re;
        if (redraw_base || redraw_baseinfo) tinfo_changed=true;
        if (redraw_base) {
            draw_base(base,text);
            for (unsigned int i=0; i<boost_effects.size(); i++) {
              draw_effect(base,boost_effects[i]);
            }
        }
        if (redraw_baseinfo && levelnb>0) draw_baseinfo(base,text);


	if (levelnb>0) {
	  otre.x = //0; //level->x; //
	    WIGGLE_X*sin(oposx*M_PI/WIGGLE_XS);//+level->x;
	  otre.y = //0; //level->y; //
	    WIGGLE_Y*sin(oposy*M_PI/WIGGLE_YS);//+level->y;
	}
/*	re.w=level->w;  //SCREENWIDTH-INFOWIDTH;
	re.h=level->h;  //SCREENHEIGHT;
	re.x=level->x;
	re.y=level->y;*/
	re.w=SCREENWIDTH-INFOWIDTH;
	re.h=SCREENHEIGHT;
	re.x=0;
	re.y=0;
        if (levelnb<1) {
            SDL_BlitSurface(base,NULL,surface,&otre);
	} else if (tinfo_changed) {
            SDL_BlitSurface(base,&re,surface,&otre);
	    re.w=INFOWIDTH;
	    re.h=SCREENHEIGHT;
	    re.x=SCREENWIDTH-INFOWIDTH;
	    re.y=0;
            SDL_BlitSurface(base,&re,surface,&re);
	} else {
	    SDL_BlitSurface(base,&re,surface,&otre);
	    re.w=INFOWIDTH;
	    re.h=SCREENHEIGHT;
	    re.x=SCREENWIDTH-INFOWIDTH;
	    re.y=0;
            SDL_BlitSurface(infocache,&re,surface,&re);
	}
        if (levelnb == -1 && helpscreen != 0) return;

	if (levelnb>0) {
	  otre.x = 2*WIGGLE_X*sin(oposx*M_PI/WIGGLE_XS)/3;
	  otre.y = 2*WIGGLE_Y*sin(oposy*M_PI/WIGGLE_YS)/3;
	}

	if (levelnb>0) {
	  if (buildmenu) draw_buildmenu(surface,level->m(sr,sc),text);
	  else draw_info(surface,level->m(sr,sc),text);
	}

	re.x = 0;
	re.y = 0;
	re.w = SCREENWIDTH-INFOWIDTH;
	re.h = SCREENHEIGHT;
        if (levelnb>0) SDL_SetClipRect(surface,&re);

        /*   overlay                 screen
                D |    C                   |
            ------|----------        A     |  B
                B |    A        -----------|------
                  |                  C     |  D
        */
        if (detail>2 && levelnb>=0 && overlay && !design) {
           SDL_SetAlpha(overlay,SDL_SRCALPHA,50+30*sin(0.02*clock));
           //60+40*sin((oposx+oposy)*M_PI/160));
           re.x = oposx;
           re.y = oposy;
           re.w = 800-oposx;
           re.h = 480-oposy;
           SDL_Rect tre;
           tre.x=tre.y=0;
           SDL_BlitSurface(overlay,&re,surface,&tre);  // A
           re.x = 0;
           re.y = oposy;
           re.w = oposx;
           re.h = 480-oposy;
           tre.x = 800-oposx;
           SDL_BlitSurface(overlay,&re,surface,&tre);  // B
           re.y = 0;
           re.h = oposy;
           tre.y = 480-oposy;
           SDL_BlitSurface(overlay,&re,surface,&tre);  // D
           re.x = oposx;
           re.w = 800-oposx;
           tre.x = 0;
           SDL_BlitSurface(overlay,&re,surface,&tre);  // C
        }

	re.x = 0;
	re.y = 0;
        re.w = GRID;
        re.h = GRID;
        for (unsigned int i=0; i<enemy.size(); i++) {
	    if (levelnb == -1 && (i==0 || enemy[i].r > enemy[i-1].r)) {
		int x1 = level->x + GRID*1 + GRID/2;
		int y1 = level->y + GRID*enemy[i].r + GRID/2;
		int x2 = level->x + GRID*5 + GRID/2;
		int y2 = level->y + GRID*enemy[i].r + GRID/2;
		//printf("enemy %i, (%i,%i) to (%i,%i)\n",i,x1,y1,x2,y2);
		bool mutated=(enemy[i].unpredictable < 0);
		bool swimmer=(enemy[i].swimmer);
		bool o=(enemy[i].flyer || enemy[i].berserker);

		int cr=255; int cg=255; int cb=0; // bacteria: yellow
		if (swimmer) {cr = 0; cg = 180; cb = 255; } //viruses: greenish blue
		if (o && !swimmer) {cr = 255; cg = 180; cb = 0; } // berserker: orange/red
		if (o && swimmer) {cr = 100; cg = 255; cb = 180; } // flying virus: blueish green
		if (mutated && !swimmer) {cr = 100; cg = 200; cb = 0;} // mutated: foul green
		if (mutated && swimmer) {cr = 0; cg = 160; cb = 200;} // mutated virus: foul blue

		aalineRGBA(surface,x1,y1,x2,y2,cr,cg,cb,180);
//		aalineRGBA(surface,x1,y1,x2,y2,255-200*mutated,100+155*mutated,255*enemy[i].swimmer,120-enemy[i].flyer*70);
	    }
            re.x = otre.x+level->x+enemy[i].c*GRID + enemy[i].offset*enemy[i].dc;
            re.y = otre.y+level->y+enemy[i].r*GRID + enemy[i].offset*enemy[i].dr;
            draw_enemy(&re,surface,enemy[i]);
        }
        if (detail>0)
        for (unsigned int i=0; i<effects.size(); i++) {
            draw_effect(surface,effects[i]);
        }




        if (levelnb > 0) {
          for (unsigned int i=0; i<level->map.size(); i++) {
            if (tl->istower[level->map[i].type])
              draw_hpbar(surface,level->map[i]);
          }
          re.w = GRID;
          re.h = GRID;
          re.x = level->x+sc*GRID+otre.x;
          re.y = level->y+sr*GRID+otre.y;
          draw_selection(re,surface);
          draw_nubselection(surface);
	}
        
        if (levelnb >= 0 && detail>1 && !design) {
	Enemy ce;
	int cue=currenemy;
	int cuw=currwave;


	// draw next enemy
	ce = level->wave[cuw*level->sizewave + cue];
	while(cuw<level->numwaves && (ce.type == '-' || ce.type == '*')) {
	  if (++cue >= level->sizewave || ce.type == '*') {cuw++; cue=0;}
	}
	if (cuw<level->numwaves) {
	    int pos = next_enemy_pos(cuw,cue);
	    ce.init(level->e_initr[pos],level->e_initc[pos]);
	    el->init(ce);
//	    printf("clock %i, show %c\n",clock,ce.type);
	    int unpred = ce.unpredictable;
	    ce.unpredictable=0;  // need to do this to keep things deterministic in case this frame gets dropped
	    choosedir(ce);
	    ce.unpredictable=unpred;
	    SDL_Rect nre;
	    nre.w = GRID;
            nre.h = GRID;
            nre.x = otre.x+level->x+level->e_initc[pos]*GRID - ce.dc*GRID*(spawntime()-spawnclock)/spawntime()/2;
            nre.y = otre.y+level->y+level->e_initr[pos]*GRID - ce.dr*GRID*(spawntime()-spawnclock)/spawntime()/2;
            ce.hp = ce.hp*spawnclock/spawntime();
            draw_enemy(&nre,surface,ce);
            filledCircleRGBA(surface,otre.x+level->x+level->e_initc[pos]*GRID+GRID/2,otre.y+level->y+level->e_initr[pos]*GRID+GRID/2,
                14+14*(spawnclock)/spawntime(),255,200,100+155*(spawntime()-spawnclock)/spawntime(),
                30+150*(spawntime()-spawnclock)/spawntime());
	}
	
	if (levelnb>0) {
        const int epreviewnb = 24;
        const int epreviewW = 624;
	re.w=epreviewW;
	re.h=30;
	re.x=8;
	re.y=450;
        boxRGBA(surface,0,455,639,479,0,0,0,64);
        SDL_SetClipRect(surface,&re);
        re.w=re.h=20;
        re.y=455;
	cue=currenemy;
	cuw=currwave;
        int offset = -(epreviewW/epreviewnb) * spawnclock/spawntime();
        if (clock<=FPS*3) { offset+= (FPS*3-clock) * (epreviewW/epreviewnb)/spawntime(); }
	for (int i=0; i<=epreviewnb; i++) {
//          re.w=re.h=20+12-3.0*(1.0*offset/16.0+i);
//          re.y=80-0.75*re.h;
	  ce = level->wave[cuw*level->sizewave + cue++];
	  ce.dr = 0;
	  ce.dc = -1;
	  if (cuw >= level->numwaves) break;
	  int xpos=epreviewW*i/(epreviewnb)+offset+20;
	  if (ce.type == '*' || cue > level->sizewave) {
	    cuw++;
	    if (cuw >= level->numwaves) {
	      boxRGBA(surface,10+xpos+re.w/3,re.y,10+xpos+2*re.w/3,re.y+re.h,0,250,0,200);
	      break;
	    }
	    cue=0;
	    boxRGBA(surface,xpos+re.w/2-1,re.y,xpos+re.w/2+1,re.y+re.h,250,250,250,100);
  	  } else if(ce.type != '-') { // use - to have pauses in a wave
	    //if (i==0 && clock%5<2) continue;
	    ce.init(level->e_initr[0],level->e_initc[0]);
	    el->init(ce);
	    re.x = xpos;
	    draw_enemy(&re,surface,ce);
	  }
	}
	}
	}
        SDL_SetClipRect(surface,NULL);
        if (levelnb > 0 && wavewait>0) {
	    char msg[20];
	    snprintf(msg,20,"%i",wavewait/FPS);
            text->drawtext(msg,surface,3,460,white,text->tiny);
	}
        if (aiming && levelnb > 0) {
            boxRGBA(surface,150,8,490,34,0,0,0,170);
            text->drawtext_cc("Tap where this unit should aim",surface,320,21,white,text->small);
        }
        if (gameover>0) {
         if (dead) {
           if (gameover<43)
           boxRGBA(surface,SCREENWIDTH,0,0,SCREENHEIGHT,100,0,0,255-gameover*6);
         } else {
           if (gameover<64)
           boxRGBA(surface,SCREENWIDTH,0,0,SCREENHEIGHT,255,255,255,255-gameover*4);
         }
        }

        if (paused && realtime) {
  	  if (predraw_base) {
            boxRGBA(surface,0,0,SCREENWIDTH,SCREENHEIGHT,100,100,100,100);
            boxRGBA(surface,SCREENWIDTH-INFOWIDTH+10,310,SCREENWIDTH-10,460,0,0,0,200);
            rectangleRGBA(surface,SCREENWIDTH-INFOWIDTH+10,310,SCREENWIDTH-10,460,255,255,255,200);
            text->drawtext_cc("Paused",surface,720,335,white,text->big);
            UIButton b[4];
            int n = pause_buttons(b);
            for (int i=0; i<n; i++) ui_draw_button(surface,text,b[i]);
            n = top_buttons(b);
            for (int i=0; i<n; i++) ui_draw_button(surface,text,b[i]);
            SDL_Flip(surface);
  	  }
  	  redraw_base=false;
  	  return;
        }

//        if (levelnb) SDL_Flip(surface);  // else the menu has to flip it
}

void go_dir(Thing &t, int d) {
    t.dr = 0;
    t.dc = d;
    t.sdr = 0;
    t.sdc = d;
    t.mdr = 0;
    t.mdc = d;
    t.msdr = 0;
    t.msdc = d;
    t.odr = 0;
    t.odc = d;
    t.osdr = 0;
    t.osdc = d;
}

void Game::init_help() {
    int r = 0;
    int c = 1;
    for (r=0; r<15; r++) go_dir(level->m(r,c),2);
    c = 3;
    for (r=0; r<15; r++) go_dir(level->m(r,c),2);
    c = 5;
    for (r=0; r<15; r++) go_dir(level->m(r,c),-1);
    c = 4;
    for (r=0; r<15; r++) go_dir(level->m(r,c),-2);
    c = 2;
    for (r=0; r<15; r++) go_dir(level->m(r,c),-1);
    c = 1;
    r = 0;
    while(1) {
	Enemy ce = level->wave[currwave*level->sizewave + currenemy++];
	if (ce.type == '*' || currenemy > level->sizewave) {
	    break;
	} else {
	    ce.init(r++,c);
	    el->init(ce);
	    choosedir(ce);
	    enemy.push_back(ce);
	}
    }
}
void Game::init() {
    enemy.clear(); // = std::vector<Enemy>();
    effects.clear(); // = std::vector<Effect>();
    boost_effects.clear(); // = std::vector<Effect>();
    el = NULL;
    tl = NULL;
    clock = 0;
    spawnclock = 0;
    wavewait = 0;
    currwave = 0;
    currenemy = 0;
    sr = sc = 0;
    redraw_base = true;
    redraw_baseinfo = true;
    can_build_cache = false;
    can_build_cache_r = -1;
    can_build_cache_c = -1;
    speed=1;
    buildmenu=false;
    buildsel=0;
    buildpos=false;
    tinfo_changed=true;
    if (!realtime) paused=true;
    modechanged=0;
    show_nub=0;
    waitnubrepeat=0;
    confirmdestroy=false;
    oposx=oposy=0;
    odx=1;
    ody=0;
    otre.x=otre.y=0;
    WIGGLE_XS = 10;
    WIGGLE_YS = 8;
    WIGGLE_X = 0;
    WIGGLE_Y = 0;
    gameover = 0;
    dead = false;
    eedit = false;
    used_nonrt = false;
    helpscreen = 0;
    bX = bY = bB = bBused = false;
}
bool Game::loadlevel(const char *pack, int nb, Sound *sound) {
    bool r=loadlevel(pack,nb);
    if (r) initlevel(sound);
    return r;
}
bool Game::loadlevel(const char *pack, int nb) {
    if (level) delete level;
    level = new Level(pack, nb, design);
    levelnb = nb;
    strcpy(levelpack,pack);
//    levelpack = pack;
    seed = time(NULL);
//    srand(seed);   // not used
    mdrandnb=seed;
    if (!level->loaded) return false;
    return true;
}
void Game::initlevel(Sound *sound) {
    aiming = false;
    init();

//    gold /= 4;
    gold = 0;
    gold += level->initgold*(difficulty>1?difficulty*2:1);
    sr = level->rows/2;
    sc = level->cols/2;
    if (levelnb == -1) sr=0;
    setfsrc();
    if (sound) {
	sound->playmusic(level->bgmusic);
//	printf("Loading level sounds from %s\n",level->sounds);
	sound->loadsounds(level->sounds);
    }
    if (el) {
      if (strcmp(el->myname,level->enemy_specs)) {
        delete el;
        el = new EnemyLoader(level->enemy_specs);
      }
    } else
      el = new EnemyLoader(level->enemy_specs);

    has_swimmers = has_flyers = has_swimflyers = has_mutated = has_mutatedswimmers = false;
    for(int i=0; i<level->numwaves; i++) {
	for(int j=0; j<level->sizewave; j++) {
		Enemy &e = el->enemy[level->wave[i*level->sizewave+j].type];
		if (level->wave[i*level->sizewave+j].type == '*') break;
		if (level->wave[i*level->sizewave+j].type == '-') continue;
		if (e.hp == -1) {
		    printf("Unknown enemy: %c\n",(char) level->wave[i*level->sizewave+j].type);
		    throw Exiter("Unknown enemy");
		}
		if (e.swimmer) has_swimmers=true;
		if (e.flyer || e.berserker) has_flyers=true;
		if (e.swimmer && e.flyer) has_swimflyers=true;
		if (e.unpredictable < 0) has_mutated=true;
		if (e.unpredictable < 0 && e.swimmer) has_mutatedswimmers=true;
	}
    }
    if (tl) {
      if (strcmp(tl->myname,level->techtree)) {
        delete tl;
        tl = new ThingLoader(level->techtree);
      }
    } else
      tl = new ThingLoader(level->techtree);
    if (design) {
	buildwhat = tl->ldib;
	buildopts = tl->ldibs - 1;
	buildsel = 1;
    }
    calc_boost();
    if (levelnb == -1) init_help();
	else level->initpaths(tl);
    if (levelnb >= 0 && unreachables(false) && !design) {
	level->nb_dests=-1;
	return;
    }
//    if (levelnb >= 0 && unreachables(false) && !design)
	// throw Exiter("Invalid level: cannot reach target!");

    if (levelnb <= 0) {
	level->x = 0;
	level->y = 0;
	if (levelnb==0) currwave=4;
    }
    if (levelnb >= 0) calc_boost();
//    printf("Loading level images...\n");
    IMG_Init(IMG_INIT_PNG);
    SDL_Surface *img;
    if (tiles) SDL_FreeSurface(tiles);
//    printf("Loading level tiles %s\n",level->tiles);
    img=IMG_Load(level->tiles);
    if (!img) throw Exiter("Could not load tileset.");
    tiles=SDL_DisplayFormatAlpha(img);
    SDL_FreeSurface(img);
//    printf("Loading level bg image %s\n",level->bg);
    if (levelnb == -1)
	img=IMG_Load("data/helpbg.png");
    else
	img=IMG_Load(level->bg);
    if (!img) throw Exiter("Could not load bg image.");

    basebg=SDL_DisplayFormat(img); 
    if (!basebg) throw Exiter("Problem with base bg surface.");

    if (levelnb > 0) { infocache=SDL_DisplayFormat(img); }
    base=SDL_DisplayFormat(img);
    if (!base) throw Exiter("Problem with base surface.");
    SDL_FreeSurface(img);
    char pt[250];
    snprintf(pt,250,"%s-overlay.png",level->bg);
    img=IMG_Load(pt);
    if (img) overlay=SDL_DisplayFormat(img);
    else overlay=NULL;
    SDL_FreeSurface(img);

    IMG_Quit();
//    printf("ok\n");
    if(!base) throw Exiter("ERROR: strange (not enough memory?)");
}
Game::Game() {
    aiming = false;
    level = NULL;
    show_paths = false;
    gold=0;
    tiles = NULL;
    infocache = NULL;
    base = NULL;
    basebg = NULL;
    overlay = NULL;
    controlsimg = NULL;
    paused=false;
    realtime = true;
//    design = true;
    design = false;
    position_after_build = true;
    difficulty=1.0;
    detail=3;
    init();
//    printf("Loading images...\n");
    IMG_Init(IMG_INIT_PNG);
    SDL_Surface *img;
    img=IMG_Load("data/icons.png");
    icons=SDL_DisplayFormatAlpha(img);
    SDL_FreeSurface(img);
     int i=0;
     img=IMG_Load("data/guihints/game-a-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/game-b-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/game-x-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/game-y-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/shoulder-l-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/shoulder-r-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/shoulder-l.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/shoulder-r.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/select.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/dpad-up-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/dpad-left-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/dpad-right-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/dpad-down-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/dpad-leftright-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/dpad-all-small.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     img=IMG_Load("data/guihints/start.png"); guihints[i++]=SDL_DisplayFormatAlpha(img); SDL_FreeSurface(img);
     char ghfn[40];
     for (i=0; i<26; i++) {
        snprintf(ghfn,40,"data/guihints/key-%c.png",(char) (i+'a'));
        img=IMG_Load(ghfn);
        guihints[i+16]=SDL_DisplayFormatAlpha(img);
        SDL_FreeSurface(img);
     }

    IMG_Quit();
    if(!icons) throw Exiter("ERROR: could not open icons");
    for (int i=0; i<26; i++) shortcuts[i]=' ';
}

void Game::choosedir(Enemy &e) {
	if (e.r<0
	 || e.c<0
	 || e.r>=level->rows
	 || e.c>=level->cols) throw Exiter("Illegal enemy position!");

//    printf("(clock: %i) Choosedir for %c at (%i,%i)\n",clock,(char) e.type,e.r,e.c);
    if (e.unpredictable && levelnb != -1) {
	if ((mdrand()%100) < (Uint32) (abs(e.unpredictable))) {
	    bool okdir=false;
	    int i=0;
//	    printf("(clock: %i) unpredictable move\n",clock);
	    while(!okdir && i++ < 20) {
		e.dr = mdrand()%3 - 1;
		e.dc = mdrand()%3 - 1;
//		printf("   dr=%i; dc=%i\n",e.dr,e.dc);
		if (e.dr == 0 && e.dc == 0) continue;
		if (e.r+e.dr<0) continue;
		if (e.c+e.dc<0) continue;
		if (e.r+e.dr>=level->rows) continue;
		if (e.c+e.dc>=level->cols) continue;
		if (e.flyer && (level->canwalk(tl,e.swimmer,e.r+e.dr,e.c+e.dc) ||
			        tl->istower[level->m(e.r+e.dr,e.c+e.dc).type])) {
			okdir = true;
		}
		if (!level->canwalk(tl,e.swimmer,e.r+e.dr,e.c+e.dc)
		 || !level->canwalk(tl,e.swimmer,e.r,e.c+e.dc)
		 || !level->canwalk(tl,e.swimmer,e.r+e.dr,e.c)) continue;
		okdir = true;
	    }
//	    printf("   FOUND dr=%i; dc=%i\n",e.dr,e.dc);
	    if (okdir) return;
	}
    }
    if (e.berserker || e.flyer) {
      if (e.swimmer) {
	e.dr = level->m(e.r,e.c).osdr;
	e.dc = level->m(e.r,e.c).osdc;
      } else {
	e.dr = level->m(e.r,e.c).odr;
	e.dc = level->m(e.r,e.c).odc;
      }
      //   4C
      //   13B    enemy at pos A, can it move to B or C?
      //   A25
      if (!e.flyer && 
         (!level->canwalk(tl,e.swimmer,e.r+e.dr,e.c+e.dc) // B or C
         || !level->canwalk(tl,e.swimmer,e.r+e.dr/2,e.c)  // 1 (if C)
         || !level->canwalk(tl,e.swimmer,e.r,e.c+e.dc/2)  // 2 (if B)
         || !level->canwalk(tl,e.swimmer,e.r+e.dr/2,e.c+e.dc) // 3 (if C)
         || !level->canwalk(tl,e.swimmer,e.r+e.dr,e.c+e.dc/2) // 3 (if B)
         // towers at 4 and 5 don't block berserkers
         )) {
        e.dr = e.dc = 0;
      }
    } else if (e.unpredictable < 0) { // mutated
      if (e.swimmer) {
	e.dr = level->m(e.r,e.c).msdr;
	e.dc = level->m(e.r,e.c).msdc;
      } else {
	e.dr = level->m(e.r,e.c).mdr;
	e.dc = level->m(e.r,e.c).mdc;
      }
    } else {
      if (e.swimmer) {
	e.dr = level->m(e.r,e.c).sdr;
	e.dc = level->m(e.r,e.c).sdc;
      } else {
	e.dr = level->m(e.r,e.c).dr;
	e.dc = level->m(e.r,e.c).dc;
      }
    }
    if (e.r+e.dr<0 ||
        e.c+e.dc<0 ||
        e.c+e.dc>=level->cols ||
        e.r+e.dr>=level->rows)
        throw Exiter("Trying to move enemy outside of map!");
    if (e.r+e.dr<0) e.dr=0;
    if (e.c+e.dc<0) e.dc=0;
    if (e.c+e.dc>=level->cols) e.dc=0;
    if (e.r+e.dr>=level->rows) e.dr=0;
}
bool Game::check_block_walls(float r1, float c1, float r2, float c2, bool tower) {
    // just check some points on the line, 50 or so should be enough
    for (float a=0.0; a < 1.0; a += 0.02) {
      int r = a*r2+(1-a)*r1;
      int c = a*c2+(1-a)*c1;
      if (r==(int)r1 && c==(int)c1) continue; // no self-blocking
      int t = level->m(r,c).type;
      if (!tower && tl->blocks_enemy_attacks[t]) return false;
      // only applicable for walls (!canwalk), safe paths should not block
      if (tower && tl->blocks_tower_attacks[t] && !tl->canwalk[t]) return false;
    }
    return true;
}
bool Game::in_range(Thing &t, Enemy &e, float range, bool tower) {
    if (tower && tl->onlyhitswalk[t.type] && e.swimmer) return false;
    if (tower && tl->onlyhitsswim[t.type] && !e.swimmer) return false;
    if (tower && tl->mintargetmaxhp[t.type] > el->enemy[e.type].maxhp) return false;
    if (tower && tl->memory[t.type] && t.targettype && t.targettype != e.type) return false;
    int er = (int) (0.5 + e.r + e.dr*e.offset/GRID); // nearest tile
    int ec = (int) (0.5 + e.c + e.dc*e.offset/GRID);
    if (tower && tl->blocks_tower_attacks[level->m(er,ec).type]) return false; // safe path
    float rdiff = (t.r+(tower?t.roff/GRID:0) - (e.r + e.dr*e.offset/GRID));
    float cdiff = (t.c+(tower?t.coff/GRID:0) - (e.c + e.dc*e.offset/GRID));
    float sqdist = rdiff*rdiff + cdiff*cdiff;
    if (sqdist > range) return false;
    return check_block_walls(t.r+0.5,t.c+0.5, e.r+0.5+e.dr*e.offset/GRID,e.c+0.5+e.dc*e.offset/GRID, tower);
}
bool Game::in_range(Thing &t, Thing &e, float range) {
    float rdiff = (t.r+t.roff/GRID - e.r);
    float cdiff = (t.c+t.coff/GRID - e.c);
    float sqdist = rdiff*rdiff + cdiff*cdiff;
    if (sqdist > range) return false;
    return check_block_walls(t.r+0.5,t.c+0.5, e.r+0.5,e.c+0.5, true);
}
int Game::find_target(Thing &t, Sound *sound) {
    int target = -1;
    for (unsigned int i=0; i<enemy.size(); i++) {
	if (in_range(t,enemy[i],tl->range(t),true)) {
	    if (t.mode == 0 || t.mode == 1) {
		target = i;
		break;
	    } else if (t.mode == 2) {
		if (target == -1 || enemy[i].hp < enemy[target].hp)
		    target = i;
	    } else if (t.mode == 3) {
		if (target == -1 || enemy[i].hp > enemy[target].hp)
		    target = i;
	    } else if (t.mode == 4) {
		if (target == -1 || enemy[i].speed > enemy[target].speed)
		    target = i;
	    } else if (t.mode == 5) {
		if (target == -1 || enemy[i].aggressive > enemy[target].aggressive)
		    target = i;
	    }
	}
    }
    // laser
    if (sound && target != t.target && tl->bs[t.type]==1) {
        if (t.soundchannel != -1) sound->stoploopsound(t.soundchannel);
        if (target != -1)
          t.soundchannel = sound->loopsound(t.type,254*(enemy[target].c + enemy[target].dc*enemy[target].offset/GRID)/(level->cols-1));
    }
    t.target = target;
    return target;
}
void Game::calc_boost() {
       boost_effects.clear();
	// recompute extra dmg
	for(unsigned int i=0; i<level->map.size(); i++) {
	    if (!tl->exists[level->map[i].type]) {
	      printf("Unknown tile: %c\n",(char) level->map[i].type);
	      throw Exiter("Unknown tile!");
	    }
	    if (tl->istower[level->map[i].type]) {
	      level->map[i].oldboost=level->map[i].boost;
	      level->map[i].boost=1;
	    }
	    level->map[i].mdmg=0;
	}

	for(unsigned int i=0; i<level->map.size(); i++) {
	    int tt=level->map[i].type;
	    if (tl->boosting(level->map[i])) {
		for(unsigned int j=0; j<level->map.size(); j++) {
		    if (j != i && tl->istower[level->map[j].type] && 
		      in_range(level->map[i],level->map[j],tl->range(level->map[i]))) {
			Effect e;
			e.type = BOOST;
			e.x1 = level->map[i].c*GRID + level->x + GRID/2;
			e.y1 = level->map[i].r*GRID + level->y + GRID/2;
			e.x2 = level->map[j].c*GRID + level->x + GRID/2;
			e.y2 = level->map[j].r*GRID + level->y + GRID/2;
			e.size = 1+10*tl->boosting(level->map[i]);
			e.dmg = 0;
			e.bs = tl->bs[tt];
			boost_effects.push_back(e);
			level->map[j].boost *= (1+tl->boosting(level->map[i]));
		    }
		}
	    }
	}
	for(unsigned int i=0; i<level->map.size(); i++) {
	    if (tl->dmg(level->map[i])>0) {
		for(unsigned int j=0; j<level->map.size(); j++) {
		    if (in_range(level->map[i],level->map[j],tl->range(level->map[i])))
		       level->map[j].mdmg += tl->dmg(level->map[i]);
		}
	    }
	}
	for(unsigned int i=0; i<level->map.size(); i++) {
	    if (tl->istower[level->map[i].type]) {
	      if (level->map[i].oldboost != level->map[i].boost) {
	        redraw_base=true;
	        break;
	      }
	    }
	}
}
void Game::stopsound(Thing &t, Sound *sound) {
	if (sound && t.soundchannel != -1) {
		sound->stoploopsound(t.soundchannel);
		t.soundchannel = -1;
	}
}
int Game::spawntime() {
  int st=0;
  if (levelnb==0) {
     st=20;
  } else if (level->numwaves<=40) {
     st = 50-currwave;
  } else {
     st = 3 + level->numwaves - currwave;
  }
  st = st/difficulty;
  if (st<2) st=2;
  return st;
}
int Game::next_enemy_pos(int cw, int ce) {
    if (level->wavesource[cw] == 0) { // default algorithm
	int pos = 0;
	if (cw < level->nb_e_locs) pos = cw;
	else if (1+cw < 2*level->nb_e_locs) pos = (cw + ce) % (2 + cw - level->nb_e_locs);
	else pos = (3*cw + 7*ce) % (level->nb_e_locs);
	return pos;
    } else if (level->wavesource[cw] == -1) { // predictable from all sources
	return ce % (level->nb_e_locs);
    } else if (level->wavesource[cw] == -2) { // pseudorandomly from all sources
	return mrand() % (level->nb_e_locs);
    } else return level->wavesource[cw]-1;
}
int Game::lives_left() {
    int ll=0;
    for(unsigned int i=0; i<level->map.size(); i++) {
	if (level->map[i].type == '*')
		ll += level->map[i].hp;
    }
    return ll;
}
int Game::do_step(Sound *sound) {
  if (waitnubrepeat>0) waitnubrepeat--;
  if (design) {
    clock++;
    return 0;
  }
  if (paused) return 0;

  effects.clear();
  Effect e;

  for(int times=0; times<speed; times++) {
  clock++;
  if (speed>1 && clock%30==0) {
    gold += (speed+1)/sqrt(difficulty);
    redraw_baseinfo=true;
  }

  if (detail>0) {
           oposx += odx*speed;
           oposy += ody*speed;
           if (clock%16 == 1) {
             odx = sin(0.001*(clock+5000));
             ody = cos(0.001*(clock+5000));
           }
           if (oposx>=800) oposx -= 800;
           if (oposx<0) oposx += 800;
           if (oposy<0) oposy += 480;
           if (oposy>=480) oposy -= 480;
           if (WIGGLE_X>0) WIGGLE_X -= 1+WIGGLE_X/10;
           if (WIGGLE_Y>0) WIGGLE_Y -= 1+WIGGLE_Y/10;
  }
  if (gameover) {
    speed = 1;
    gameover--;
    if (gameover==0) {
      if (dead) return -1;
      else return 1;
    }
    if (dead) return 0;
  }


  if (levelnb != -1) {
  // spawn enemies
  if (currwave < level->numwaves) {
    if (wavewait > 0) {
	wavewait--;
	if (difficulty<0.7 && wavewait == 0 && !enemy.empty())
	    wavewait = 1;
	if (enemy.empty()) wavewait = 0;
    } else if ((clock>FPS*3 || levelnb==0) && spawnclock++ >= spawntime()) {
        spawnclock = 0;
        mrandnb = mdrandnb; // ensure determinism (for replays)
	int pos = next_enemy_pos(currwave,currenemy);
	mdrandnb = mrandnb;
	Enemy ce = level->wave[currwave*level->sizewave + currenemy++];
	if (ce.type == '*' || currenemy > level->sizewave) {
	    if (levelnb>0) currwave++;
	    currenemy=0;
	    redraw_baseinfo=true;
	    wavewait = 440-difficulty*200;
	} else if(ce.type != '-') { // use - to have pauses in a wave
	    ce.init(level->e_initr[pos],level->e_initc[pos]);
	    el->init(ce);
//	    printf("clock %i, spawn %c\n",clock,ce.type);
	    choosedir(ce);
	    float hpscale = (1.0 + currwave/5.0)*difficulty;
	    ce.hp *= hpscale;
	    ce.maxhp *= hpscale;
	    enemy.push_back(ce);
	    if (sound) sound->playsound(0,254*(level->e_initc[pos])/(level->cols-1));
	}
    }
  } else if (!gameover) {
    if (enemy.empty()) {
	gameover=66;
	//return 1; // level done
    }
  }
  // reset enemy speed
  for (unsigned int i=0; i<enemy.size(); i++) {
    enemy[i].speed = el->enemy[enemy[i].type].speed;
  }

  // let towers/terrain do their things
  if (clock % 1 == 0) {
	for(unsigned int i=0; i<level->map.size(); i++) {
	    int tt=level->map[i].type;
	    int cclock=clock + 31*level->map[i].r + 97*level->map[i].c; // make the towers not synced
	    // regenerate
	    if (tl->regen[tt]>0 && level->map[i].hp <= tl->maxhp(level->map[i])
	        && cclock % tl->bs[tt] == tl->bs[tt]-1) {
			level->map[i].hp += tl->regeneration(level->map[i]);
			if (level->map[i].hp > tl->maxhp(level->map[i]))
			    level->map[i].hp = tl->maxhp(level->map[i]);
			if (level->map[i].c == sc && level->map[i].r == sr)
			    tinfo_changed=true;
	    }
	    // produce energy
	    if (tl->regen[tt]<0 && !level->map[i].building
	        && cclock % tl->bs[tt] == tl->bs[tt]-1) {
			gold -= tl->regeneration(level->map[i]);
			redraw_baseinfo=true;
	    }
	    // build timer progress
	    if (tl->istower[tt] && level->map[i].building>0) {
		level->map[i].building--;
	    }
	    // die
	    if (tl->istower[tt] && level->map[i].hp <= 0) {
//			printf("tower %c at (%i,%i) destroyed\n",level->map[i].type,level->map[i].r,level->map[i].c);
			level->map[i].type = level->map[i].origtype;
			level->map[i].mode = 0;
			level->map[i].exp = 0;
			level->map[i].targettype = 0;
			level->compute_paths(tl);
			redraw_base = true;
			calc_boost();
			if (buildmenu && sc==level->map[i].c && sr==level->map[i].r)
			    buildmenu = false;
			stopsound(level->map[i],sound);
			if (sound) sound->playsound(5,254*(level->map[i].c)/(level->cols-1));
			WIGGLE_X += 10+tl->sell_value[tt]/5;
			WIGGLE_Y += 10+tl->sell_value[tt]/5;
			continue;
	    }
	    // poison
	    if (!tl->istower[tt] && tl->healing(level->map[i])) {
		for(unsigned int j=0; j<level->map.size(); j++) {
		    if (j != i && tl->istower[level->map[j].type]
		      && in_range(level->map[i],level->map[j],tl->range(level->map[i]))) {
			//Effect e;
			e.type = tt;
			e.x1 = level->map[i].c*GRID + level->x + GRID/2;
			e.y1 = level->map[i].r*GRID + level->y + GRID/2;
			e.x2 = level->map[j].c*GRID + level->x + GRID/2;
			e.y2 = level->map[j].r*GRID + level->y + GRID/2;
			e.size = 1+abs(tl->healing(level->map[i]));
			e.dmg = 0;
			e.bs = tl->bs[tt];
			e.clock = cclock;
			if (!times) effects.push_back(e);
			if (cclock % tl->bs[tt] == tl->bs[tt]-1) {
			    level->map[j].hp += tl->bs[tt]*tl->healing(level->map[i]);
			    if (level->map[j].hp > tl->maxhp(level->map[j]))
				level->map[j].hp = tl->maxhp(level->map[j]);
			}
		    }
		}
	    }
	    // healers
	    if (tl->istower[tt] && !level->map[i].building && tl->healing(level->map[i])) {
	      int lowest=-1;
	      bool damager = (tl->healing(level->map[i]) < 0);
	      for(unsigned int j=0; j<level->map.size(); j++) {
		    if (j != i && tl->istower[level->map[j].type] && 
		      (level->map[j].hp < tl->maxhp(level->map[j]) || damager )
		      && in_range(level->map[i],level->map[j],tl->range(level->map[i]))) {
		        if (lowest==-1 || (damager && level->map[j].hp > level->map[lowest].hp) 
		                 || (!damager && level->map[j].hp < level->map[lowest].hp))
		    	    lowest=j;
		    }
	      }
	      if (lowest != -1) {
		int j=lowest;
		//Effect e;
		e.type = HEAL;
		e.x1 = level->map[i].c*GRID + level->x + GRID/2;
		e.y1 = level->map[i].r*GRID + level->y + GRID/2;
		e.x2 = level->map[j].c*GRID + level->x + GRID/2;
		e.y2 = level->map[j].r*GRID + level->y + GRID/2;
		e.size = 1+abs(tl->healing(level->map[i]));
		e.dmg = tl->healing(level->map[i]);
		e.bs = tl->bs[tt];
		e.clock = cclock;
		if (!times) effects.push_back(e);
		if (cclock % tl->bs[tt] == tl->bs[tt]-1) {
		    level->map[j].hp += tl->bs[tt]*tl->healing(level->map[i]);
		    if (level->map[j].hp > tl->maxhp(level->map[j]))
			level->map[j].hp = tl->maxhp(level->map[j]);
		}
		if (level->map[j].c == sc && level->map[j].r == sr)
		    tinfo_changed=true;
		
                if (sound && level->map[i].soundchannel == -1) 
	          level->map[i].soundchannel=sound->loopsound(tt,254*(level->map[j].c)/(level->cols-1));
	      } else {
                stopsound(level->map[i],sound);
	      }
	    }

	    if (!tl->istower[tt] && tl->dmg(level->map[i])) {
		for (unsigned int j=0; j<enemy.size(); j++) {
		    if (in_range(level->map[i],enemy[j],tl->range(level->map[i]),true)) {
			hit(level->map[i],j,sound,times);
		    }
		}
	    }

	    if (tl->istower[tt] && !level->map[i].building && (tl->dmg(level->map[i])||tl->slowing(level->map[i]))) {
	      if (level->map[i].mode < 6) {
		int t=level->map[i].target;
		if (t == -1 || t >= (int)enemy.size()
		    || !in_range(level->map[i],enemy[t],tl->range(level->map[i]),true)
		    || level->map[i].mode > 1) {
		    if (cclock % tl->bs[tt] == 0)
			t = find_target(level->map[i],sound);
		    else {
			if (t != -1 && !in_range(level->map[i],enemy[t],tl->range(level->map[i]),true))
				 t = -1;
			// let the bullet still land even if the enemy went out of range
		    }
		}
		if (t != -1) hit(level->map[i],t,sound, times);
	      } else {
	        // multi-hit mode
	        int count=0;
		for (unsigned int j=0; j<enemy.size(); j++) {
		    if (in_range(level->map[i],enemy[j],tl->range(level->map[i]),true)) {
			hit(level->map[i],j,(count==0?sound:NULL),times);
			count++;
			if (count>3) break; // keep it sane, 4 bullets is enough
		    }
		}
	      }
	    }
	}
  }
  }

  // move enemies
  if (clock % 1 == 0)
      for (unsigned int i=0; i<enemy.size(); i++) {
        if (enemy[i].hp <= 0) {
	    gold += enemy[i].bonus;
	    redraw_baseinfo = true;
	    if (sound) sound->playsound(2,254*(enemy[i].c + enemy[i].dc*enemy[i].offset/GRID)/(level->cols-1));
	    for(unsigned int j=0; j<level->map.size(); j++) {
		if (tl->istower[level->map[j].type] && level->map[j].target == (int)i) {
			level->map[j].target = -1;
			stopsound(level->map[j],sound);
		}
		// energy bonus
		if (tl->istower[level->map[j].type] && tl->regen[level->map[j].type]<0 
		    && !level->map[j].building
		    && in_range(level->map[j],enemy[i],tl->range(level->map[j]),true)) {
			gold -= tl->regeneration(level->map[j]);
			redraw_baseinfo=true;
		}
	    }
	    enemy.erase(enemy.begin()+i);
	    i--;
	    continue;
        }
        // special case: cancer cells
        if (enemy[i].type == 'C') {
	    if (enemy[i].hp < enemy[i].maxhp) {
		// regenerate
		if (clock%4 == 0)
		    enemy[i].hp += 4*(1.0 + currwave/5.0)*difficulty;
	    } else if (levelnb != -1 || enemy.size() < 30) {
		// split
		enemy[i].hp /= 2;
		Enemy ce = enemy[i];
		ce.init(enemy[i].r,enemy[i].c);
		el->init(ce);
		choosedir(ce);
		ce.hp = enemy[i].hp;
		ce.maxhp = enemy[i].maxhp;
		ce.offset = enemy[i].offset-GRID/3+mdrand()%10;
		enemy[i].offset += mdrand()%10;
		enemy.push_back(ce);
		redraw_baseinfo=true;
	    }
        }
        // shoot
        if (enemy[i].aggressive && levelnb > -1) {
            int count=0;
	    for(unsigned int j=0; j<level->map.size(); j++) {
		int tt = level->map[j].type;
		int cclock=clock+19*i;  // make them shoot not in sync
		if (tl->istower[tt] && in_range(level->map[j],enemy[i],enemy[i].range,false)) {
		    bool specialcancer = (enemy[i].type == 'C' && (tt == 'V' || tt == 'X'));
		    if (cclock%17 == 16) {
		      if (specialcancer) {
		        if (tt == 'V') level->map[j].type = 'b';
		        else level->map[j].type = 'c';
		        redraw_base=true;
		      } else {
			level->map[j].hp -= 17*enemy[i].aggressive*difficulty;
		      }
		      if (level->map[j].c == sc && level->map[j].r == sr)
		      tinfo_changed=true;
		    }
		    if (cclock%17 == 0 && sound && count==0) sound->playsound(enemy[i].type+128,254*(level->map[j].c)/(level->cols-1));
		    //Effect e;
		    e.type = 'E';
		    if (enemy[i].berserker) e.type = BERSERKER;
		    if (specialcancer) e.type = CANCER;
		    e.x1 = enemy[i].c*GRID + level->x + GRID/2 + enemy[i].dc*enemy[i].offset;
		    e.y1 = enemy[i].r*GRID + level->y + GRID/2 + enemy[i].dr*enemy[i].offset;
		    e.x2 = level->map[j].c*GRID + level->x + GRID/2;
		    e.y2 = level->map[j].r*GRID + level->y + GRID/2;
		    e.size = sqrt(enemy[i].range)*GRID;
		    e.dmg = enemy[i].aggressive*difficulty;
		    e.bs = 17;
		    e.clock = cclock;
		    if (!times) effects.push_back(e);
		    if (!enemy[i].berserker) break;
		    if (++count > 2) break;
		}
	    }
        }
        // move
	if (enemy[i].dr && enemy[i].dc) {
	    if (enemy[i].dr == 2 || enemy[i].dc == 2 || enemy[i].dr == -2 || enemy[i].dc == -2) {
		enemy[i].offset += enemy[i].speed*0.4472135955*difficulty;
	    } else {
		enemy[i].offset += enemy[i].speed*0.70710678*difficulty;
	    }
	} else {
	    if (enemy[i].dr == 2 || enemy[i].dc == 2 || enemy[i].dr == -2 || enemy[i].dc == -2) {
		enemy[i].offset += enemy[i].speed*0.5*difficulty;
	    } else {
		enemy[i].offset += enemy[i].speed*difficulty;
	    }
	}
	if (enemy[i].offset > GRID || (!enemy[i].dr && !enemy[i].dc)) {
	    if (enemy[i].offset > GRID) enemy[i].offset -= GRID;
	    enemy[i].r += enemy[i].dr;
	    enemy[i].c += enemy[i].dc;
	    choosedir(enemy[i]);
	    if (level->m(enemy[i].r,enemy[i].c).type == '*') {
		if (level->m(enemy[i].r,enemy[i].c).hp>0 && --level->m(enemy[i].r,enemy[i].c).hp < 1) {
		    if (levelnb==0) return -1; // game over
		    gameover=2*FPS;
		    dead = true;
		}
		enemy[i].hp = 0; // kill it
		gold -= enemy[i].bonus*5/4;
		redraw_base = true;
		char msg[50];
		if (level->m(enemy[i].r,enemy[i].c).hp > 1)
		  snprintf(msg,50,"%i cells left...",level->m(enemy[i].r,enemy[i].c).hp);
		else if (level->m(enemy[i].r,enemy[i].c).hp == 1)
		  snprintf(msg,50,"Only 1 cell left!");
		else
		  snprintf(msg,50,"Last cell is dead...");
		
		if (sound) sound->speak(msg);
		WIGGLE_X = 60-3*level->m(enemy[i].r,enemy[i].c).hp;
		WIGGLE_Y = 60-3*level->m(enemy[i].r,enemy[i].c).hp;
	    }
	}
      }
    }
    return 0;
}

void Game::hit(Thing &th, int t, Sound *sound, int times) {
	int tt=th.type;
	int cclock=clock + 31*th.r + 97*th.c; // make the towers not synced
	if (cclock % tl->bs[tt] == tl->bs[tt]-1) {
	    enemy[t].hp -= tl->bs[tt] * tl->dmg(th);
	    if (enemy[t].hp < 0) th.exp++;
	    if (enemy[t].hp < 0 && tl->memory[tt] && th.targettype==0) {
		th.targettype=enemy[t].type;
		redraw_base = true;
	    }
	    if (tl->slowing(th)) {
	      enemy[t].speed = enemy[t].speed / tl->slowing(th);
	    }
	}
	if (tl->bs[tt]>1 && cclock % tl->bs[tt] == 0 && sound )
	    sound->playsound(tt,254*(enemy[t].c + enemy[t].dc*enemy[t].offset/GRID)/(level->cols-1));

	if (times) return;

	Effect e;
	e.type = tt;
	e.x1 = th.c*GRID + level->x + GRID/2;
	e.y1 = th.r*GRID + level->y + GRID/2;
	e.x2 = enemy[t].c*GRID + level->x + GRID/2 + enemy[t].dc*enemy[t].offset;
	e.y2 = enemy[t].r*GRID + level->y + GRID/2 + enemy[t].dr*enemy[t].offset;
	e.size = 2+tl->dmg(th);
	e.dmg = tl->dmg(th);
	e.bs = tl->bs[tt];
	e.clock = cclock;
	effects.push_back(e);
}

bool Game::unreachables(bool swimmer) {
    for (int i=0; i<level->nb_e_locs; i++)
	if (level->m(level->e_initr[i],level->e_initc[i]).dist == INFDIST) return true;
    for (unsigned int i=0; i<enemy.size(); i++)
	if (!enemy[i].flyer && !enemy[i].berserker
	    && enemy[i].swimmer == swimmer 
	    && level->m(enemy[i].r,enemy[i].c).dist == INFDIST 
	    && level->m(enemy[i].r+enemy[i].dr,enemy[i].c+enemy[i].dc).dist == INFDIST ) return true;
    return false;
}
bool Game::canbuild() {
    if (levelnb <= 0) return false;
    Thing &t = level->m(sr,sc);
    if (! tl->canbuild[t.type]) return false;
//    if (sr == can_build_cache_r && sc == can_build_cache_c) {
//    	return can_build_cache;
//    }
    bool cb = false;
    if (tl->canbuild[t.type]) {
	int ot=t.type;
	cb = true;
	t.type = 'A'; // has to be a tower that exists
	t.hp = 1;
	level->compute_paths(false,false,tl);
	if (unreachables(false)) cb = false;
	if (cb) {
	  level->compute_paths(false,true,tl);
	  if (unreachables(true)) cb = false;
	}
	t.type = ot;
	level->compute_paths(false,true,tl);
	level->compute_paths(false,false,tl);
    }
    can_build_cache_c = sc;
    can_build_cache_r = sr;
    can_build_cache = cb;
    return cb;
}
void Game::changemode(int mc, Sound *sound) {
    if (eedit) {
	level->wavesource[sr] += mc;
	clipsel();
	return;
    }
    Thing &t = level->m(sr,sc);
    if (tl->istower[t.type] && tl->maxmode[t.type]>0) {
	t.mode = (t.mode+mc+1+tl->maxmode[t.type]) % (1+tl->maxmode[t.type]);
        tinfo_changed=true;
        modechanged=2*FPS;
        if(sound) sound->playsound(7,254*sc/(level->cols-1));
        calc_boost();
        tower_offset(0,0); // clip to acceptable range
    }
}
void Game::destroy() {
  if (confirmdestroy) {
    Thing &t = level->m(sr,sc);
    if (tl->istower[t.type]) {
	gold += tl->sell_value[t.type];
	t.type = t.origtype;
	t.mode = 0;
	t.exp = 0;
	t.targettype = 0;
	level->compute_paths(tl);
        tinfo_changed=true;
        redraw_base=true;
        calc_boost();
    }
  } else {
    confirmdestroy = true;
    tinfo_changed = true;
  }
}
void Game::heal() {
    Thing &t = level->m(sr,sc);
    if (tl->istower[t.type] && t.hp < tl->maxhp(t) && gold >= tl->sell_value[t.type]/10) {
	t.hp += tl->initial_hp[t.type]/10;
	if (t.hp > tl->maxhp(t)) t.hp = tl->maxhp(t);
	gold -= tl->sell_value[t.type]/10;
	redraw_baseinfo = true;
        tinfo_changed=true;
    }
}
void Game::quickbuild(int key, Sound *sound) {
    if (tl->canbuild[level->m(sr,sc).type] && shortcuts[key] != ' '
        && tl->exists[(int) shortcuts[key]] && tl->istower[(int) shortcuts[key]]
        && (design || gold >= totalcost(shortcuts[key]))) {
	int oldgold=gold;
	build(shortcuts[key],sound);
	if (oldgold > gold) { // something was actually built
	    gold = oldgold - totalcost(shortcuts[key]);
	}
    } else if (tl->istower[level->m(sr,sc).type]) {
	if (shortcuts[key] == level->m(sr,sc).type) shortcuts[key] = ' ';
	else if (shortcuts[key] == ' ') shortcuts[key] = level->m(sr,sc).type;
	else if (sound) sound->speak("Shortcut is already assigned."); 
	    // change this to something better? upgrade/destroy-rebuild?
    }
    // else if (sound) sound->speak("Sorry, cannot build that.");
}
void Game::build(int what, Sound *sound) {
    Thing &t = level->m(sr,sc);
    if (what == '*' && level->nb_dests >= NB_DESTS) return;
    if (what == 'E' && level->nb_e_locs >= NB_ENEMYLOCS) return;
    if ((tl->canbuild[t.type] && gold >= cost(what)) || design) {
	int ot=t.type;
	t.type = what;
	if (design) {
	    t.origtype = what;
	    level->initpaths(tl);
	} else {
	 t.hp = tl->maxhp(t);
	 level->compute_paths(false,false,tl);
	 if (unreachables(false)) {
	    t.type = ot;
	    level->compute_paths(false,false,tl);
	    return;
	 }
	 level->compute_paths(false,true,tl);
	 if (unreachables(true)) {
	    t.type = ot;
	    level->compute_paths(false,true,tl);
	    level->compute_paths(false,false,tl);
	    return;
	 }
	 level->compute_paths(true,true,tl);
	 level->compute_paths(true,false,tl);
	}
	redraw_base = true;
        tinfo_changed=true;
        calc_boost();
        if (!design) {
	  gold -= cost(what);
          t.building=tl->buildingtime[t.type];
	  for (unsigned int i=0; i<enemy.size(); i++)
	    choosedir(enemy[i]);
          if (sound) sound->playsound(10,254*sc/(level->cols-1));
          center_tower_offset();
          char msg[80];
          if (bB) snprintf(msg,80,"%s",tl->name[t.type]);
	  else snprintf(msg,80,"Building %s",tl->name[t.type]);
	  if (sound) sound->speak(msg);
        }

    } else if (tl->can_upgrade[t.type] && gold >= cost(what)) {
	gold -= cost(what);
        if (! tl->memory[t.type] && tl->memory[what]) t.exp=0;
	t.type = what;
	t.hp = tl->maxhp(t);
        t.building=tl->buildingtime[t.type];
	redraw_base = true;
        tinfo_changed=true;
        calc_boost();
	level->compute_paths(tl);
        if (sound) sound->playsound(10,254*sc/(level->cols-1));
        char msg[80];
        if (bB) snprintf(msg,80,"%s",tl->name[t.type]);
	else snprintf(msg,80,"Upgrade to %s",tl->name[t.type]);
	if (sound) sound->speak(msg);
    } else {
// not enough gold to build?
	redraw_base = true;
        tinfo_changed=true;
        if (sound) sound->playsound(6,127);
	if (sound) sound->speak("Sorry.");
    }
}
int Game::cost(int tt) {
  return (((int)(tl->cost[tt] * sqrt(difficulty)))/5)*5;
}
int Game::totalcost(int tt) {
  return (((int)(tl->totalcost[tt] * sqrt(difficulty)))/5)*5;
}
void Game::pause() {
    if (design || eedit || levelnb == -1) {
	paused = false;
	return;
    }
    paused = !paused;
    redraw_base = true;
}

void Game::start_build(Sound *sound) {
    tinfo_changed=true;
    if (buildmenu && (! position_after_build || bB || ! tl->canbuild[level->m(sr,sc).type])) {
	build(buildwhat[buildsel],sound);
	buildmenu = false;
    } else if (buildmenu) {
	if (buildpos) {
	    build(buildwhat[buildsel],sound);
	    buildpos = false;
	    buildmenu = false;
	} else {
	    buildpos = true;
//	    printf("positioning (%c)\n",buildwhat[buildsel]);
	}
    } else {
	if (!design && ! tl->canbuild[level->m(sr,sc).type]
	&&  ! (tl->istower[level->m(sr,sc).type] && tl->can_upgrade[level->m(sr,sc).type]))
	    return;
	buildmenu = true;
	if (!design) {
	    buildsel=0;
	    bB=true;
	}
	if (design) {
	    buildwhat = tl->ldib;
	    buildopts = tl->ldibs - 1;
	} else if (tl->istower[level->m(sr,sc).type]) {
	    buildwhat = tl->upgrade[level->m(sr,sc).type];
	    buildopts = tl->upgradenb[level->m(sr,sc).type]-1;
	} else {
	    buildwhat = tl->ib;
	    buildopts = tl->ibs - 1;
	}
//	printf("Build menu with %i options\n",buildopts);
    }
}
void Game::clipsel() {
   if (levelnb == -1) {
    clip(sr,-(tl->nb_towers)+9,0);
    clip(fsr,-(tl->nb_towers)+9,1);
    redraw_base=true;
    return;
   }
   if (eedit) {
    clip(sc, 0, level->sizewave-1);
    clip(sr, 0, level->numwaves-1);
    clip(fsc, 0.5, level->sizewave-0.5);
    clip(fsr, 0.5, level->numwaves-0.5);
    clip(level->wavesource[sr], -2, level->nb_e_locs);
    buildmenu = buildpos = false;
   } else {
    clip(sc, level->c0, level->cf);
    clip(sr, level->r0, level->rf);
    clip(fsc, level->c0+0.5, level->cf+0.5);
    clip(fsr, level->r0+0.5, level->rf+0.5);
   }
   if (buildpos) redraw_base=true;
   if (buildmenu && canbuild()) redraw_base=true;
   if (buildsel < 0) buildsel=0;
   if (buildsel > buildopts) buildsel=buildopts;
   if (design && bY) build(buildwhat[buildsel],NULL);
   if (design && bX) build(' ',NULL);
}
void Game::do_click(int x, int y, Sound *sound) {
	modechanged=0;
	tinfo_changed=true;
        confirmdestroy=false;
        if (levelnb == -1) {
	    if (y>440) {
		if (x<110+160) helpscreen = 0;
		else if (x<110+2*160) helpscreen = 1;
		else if (x<110+3*160) helpscreen = 2;
		redraw_base=true;
	    } else {
		if (y<200) sr += 3;
		else if (y>240) sr -= 3;
		clipsel();
		setfsrc();
	    }
        } else if (eedit) {
		// meh, needs improvement
		sc = fsc = (1.0*(x-GRID))/GRID;
		sr = fsr = (1.0*y)/GRID;
	} else if (x<SCREENWIDTH-INFOWIDTH) {
		if (aiming) {
		    // aim mode (web port): set the target area of the selected unit
		    aiming = false;
		    Thing &t = level->m(sr,sc);
		    if (tl->istower[t.type]) {
			int tc = (1.0*x-level->x)/GRID;
			int tr = (1.0*y-level->y)/GRID;
			if (tr == sr && tc == sc) center_tower_offset();
			else {
			    t.roff = y - (level->y+sr*GRID+GRID/2);
			    t.coff = x - (level->x+sc*GRID+GRID/2);
			    tower_offset(0,0); // clip to acceptable range
			}
			return;
		    }
		}
		int oldsc=sc;
		int oldsr=sr;
		sc = fsc = (1.0*x-level->x)/GRID;
		sr = fsr = (1.0*y-level->y)/GRID;
		clipsel();
		if (sr==oldsr && sc==oldsc) start_build(sound);
		else {
			if (buildmenu && !buildpos) {
				buildmenu = false;
				redraw_base = true;
			}
		}
		bB = false;
	} else {
		UIButton b[16];
		int n = info_buttons(b);
		int i = ui_find(b,n,x,y);
		if (i >= 0) {
			if (b[i].key == UIK_GAMECLICK) aiming = !aiming;
			return; // other panel buttons are handled as key presses
		}
		aiming = false;
		if (buildmenu && !buildpos) {
			int oldbs=buildsel;
			if (design)
			  buildsel = (y-BUILDMENU_LDY)/BUILDMENU_LDS;
			else {
			  if (y < buildmenu_y()-2 || y >= buildmenu_y()+BUILDMENU_S*(buildopts+1)) return;
			  buildsel = (y-buildmenu_y())/BUILDMENU_S;
			}
			clipsel();
			if (buildsel==oldbs) start_build(sound);
			bB = false;
		}
	}
}

// ---- web port: clickable side panel ----
int Game::buildmenu_y() {
  // leave room for the Cancel/Build buttons at the bottom
  int y = 446 - BUILDMENU_S*(buildopts+1);
  return y < BUILDMENU_Y ? y : BUILDMENU_Y;
}

int Game::top_buttons(UIButton *b) {
  if (levelnb <= 0 || design || eedit) return 0;
  static const char *speedlabel[10] = {"","1x","2x","3x","4x","5x","6x","7x","8x","9x"};
  int n = 0, x = 646, w = 34, y1 = 57, y2 = 81;
  b[n++] = ui_button(x,y1,x+w,y2,K1_LALT,NULL,paused?ICON_PLAY:ICON_PAUSE,paused?UI_ACTIVE:UI_NORMAL); x += w+4;
  if (speed > 1 && speed <= 9) b[n++] = ui_button(x,y1,x+w,y2,K1_LSHIFT,speedlabel[speed],ICON_NONE,UI_ACTIVE);
  else b[n++] = ui_button(x,y1,x+w,y2,K1_LSHIFT,NULL,ICON_FAST);
  x += w+4;
  b[n++] = ui_button(x,y1,x+w,y2,K1_F1,NULL,ICON_HELP); x += w+4;
  b[n++] = ui_button(x,y1,x+w,y2,K1_LCTRL,NULL,ICON_MENU);
  return n;
}

int Game::pause_buttons(UIButton *b) {
  b[0] = ui_button(660,362,780,394,K1_LALT,"Unpause",ICON_NONE,UI_PRIMARY);
  b[1] = ui_button(660,404,780,436,K1_LCTRL,"Menu");
  return 2;
}

int Game::info_buttons(UIButton *b) {
  if (levelnb <= 0 || design || eedit || !level) return 0;
  int n = 0;
  if (buildmenu) {
    if (buildpos) b[n++] = ui_button(646,410,794,440,K1_END,"Build here",ICON_NONE,UI_PRIMARY);
    else b[n++] = ui_button(724,448,794,474,K1_END,"Build",ICON_NONE,UI_PRIMARY);
    b[n++] = ui_button(646,448,716,474,K1_HOME,"Cancel");
    return n;
  }
  Thing &t = level->m(sr,sc);
  if (tl->istower[t.type]) {
    if (tl->range(t) > 0)
      b[n++] = ui_button(648,114,680,146,UIK_GAMECLICK,NULL,ICON_AIM,aiming?UI_ACTIVE:UI_NORMAL);
    if (t.hp < tl->maxhp(t)) {
      snprintf(ui_label[0],40,"Heal (-%i energy)",tl->sell_value[t.type]/10);
      b[n++] = ui_button(646,259,794,281,K1_PAGEUP,ui_label[0],ICON_NONE,
                         gold >= tl->sell_value[t.type]/10 ? UI_NORMAL : UI_DIM,true);
    }
    if (tl->maxmode[t.type] > 0) {
      b[n++] = ui_button(648,392,678,418,K1_RSHIFT,NULL,ICON_LEFT);
      b[n++] = ui_button(762,392,792,418,K1_RCTRL,NULL,ICON_RIGHT);
    }
    if (confirmdestroy) {
      b[n++] = ui_button(646,422,794,444,K1_HOME,"Keep it",ICON_NONE,UI_NORMAL,true);
      b[n++] = ui_button(646,450,794,476,K1_PAGEDOWN,"Self-destruct!",ICON_NONE,UI_DANGER);
      return n;
    }
    snprintf(ui_label[1],40,"Destroy (+%i energy)",tl->sell_value[t.type]);
    b[n++] = ui_button(646,450,794,476,K1_PAGEDOWN,ui_label[1],ICON_NONE,UI_NORMAL,true);
  }
  if (canbuild()) b[n++] = ui_button(646,422,794,446,K1_END,"Build",ICON_NONE,UI_PRIMARY);
  else if (tl->can_upgrade[t.type]) b[n++] = ui_button(646,422,794,446,K1_END,"Upgrade",ICON_NONE,UI_PRIMARY);
  return n;
}

// Which key a click stands for, if it hits one of the panel buttons.
// Clicks that return 0 are passed to do_click() (and recorded as clicks in replays).
int Game::panel_key(int x, int y) {
  UIButton b[16];
  int n = top_buttons(b);
  int i = ui_find(b,n,x,y);
  if (i >= 0) return b[i].key;
  if (paused && realtime && !design && levelnb > 0) {
    n = pause_buttons(b);
    i = ui_find(b,n,x,y);
    if (i >= 0) return b[i].key;
    return K1_LALT; // like any key: a click unpauses
  }
  n = info_buttons(b);
  i = ui_find(b,n,x,y);
  if (i >= 0 && b[i].key != UIK_GAMECLICK) return b[i].key;
  return 0;
}
void Game::setfsrc() {
   fsc = sc+0.5;
   fsr = sr+0.5;
}
void Game::sel_offset(int x, int y) {
 if (levelnb==-1) y = -y;
 confirmdestroy=false;
 if(buildmenu && !buildpos) {
   if(waitnubrepeat==0) {
     if (y>50) {buildsel++; tinfo_changed=true;}
     if (y<-50) {buildsel--;  tinfo_changed=true;}
     waitnubrepeat=4;
   }
   clipsel();
 } else {
   fsc += (0.001*x)*(0.001*abs(x))*(0.001*abs(x));
   fsr += (0.001*y)*(0.001*abs(y))*(0.001*abs(y));
   int oldsc=sc;
   int oldsr=sr;
   sc = fsc;
   sr = fsr;
   if (sr != oldsr || sc != oldsc) tinfo_changed=true;
   show_nub=10;
   bool orb=redraw_base;
   clipsel();
   if (sr != oldsr || sc != oldsc) tinfo_changed=true;
   else redraw_base=orb;
 }
}
void Game::center_tower_offset() {
  Thing &t=level->m(sr,sc);
  t.roff = t.coff = 0;
  if (tl->bboosting[t.type]) {calc_boost();}
}
void Game::tower_offset(int x, int y) {
  Thing &t=level->m(sr,sc);
  if (! tl->istower[t.type]) return;
  const float NS=0.01;
  t.roff += NS*y;
  t.coff += NS*x;
  float RTS=2*tl->range(t)+20;
  clip(t.roff, -RTS, RTS);
  clip(t.coff, -RTS, RTS);
  // ok this method stinks but it works, more or less
  while (t.roff*t.roff+t.coff*t.coff > RTS*RTS) {
    t.roff -= (t.roff>0?1:-1);
    t.coff -= (t.coff>0?1:-1);
  }
  if (tl->bboosting[t.type]) {calc_boost();}
  confirmdestroy=false;
}

void Game::move_released(SDLKey k, Sound *sound) {
    switch(k) {
	case K1_PAGEUP: bY=false; break;
	case K1_PAGEDOWN: bX=false; break;
	case K1_END: 
	    bB=false;
	    tinfo_changed=true;
	    if (bBused) { buildmenu=false; redraw_base=true; buildpos=false; confirmdestroy = false;}
	    bBused=false;
	    break;
	default: break;
    }
}
void Game::move(SDLKey k, Sound *sound) {
  modechanged=0;
  tinfo_changed=true;
  aiming=false;
  if (k != K1_PAGEDOWN) confirmdestroy=false;
  if (levelnb == -1) { // help screen
    switch(k) {
	case K1_LEFT:
	case K1_RSHIFT:
	     helpscreen--; break;
	case K1_RIGHT:
	case K1_RCTRL:
	     helpscreen++; break;
	case K1_UP: sr++; break;
	case K1_DOWN: sr--; break;
	case K1_PAGEUP: sr += 8; break;
	case K1_PAGEDOWN: sr -= 8; break;
	default: break;
    }
    if (helpscreen > 2) helpscreen = 0;
    if (helpscreen < 0) helpscreen = 2;
    clipsel();
    setfsrc();
    redraw_base=true;
    return;
  }

  if (paused && realtime) {
//  	if (k == K1_p || k == K1_LALT) {
	if (k != K1_RSHIFT && k != K1_RCTRL) {
	// prevent accidental shoulder button presses from unpausing the game
  		paused = false;
		//if (sound) sound->playmusic(level->bgmusic);
		redraw_base = true;
  	}
  } else {
   if(buildmenu && !buildpos) {
    if (bB) {
      switch(k) {
	case K1_UP: buildsel = 0; break;
	case K1_LEFT: buildsel = 1; break;
	case K1_RIGHT: buildsel = buildopts-1; break;
	case K1_DOWN: buildsel = buildopts; break;
	default: break;
      }
      if (k==K1_UP || k==K1_LEFT || k==K1_RIGHT || k==K1_DOWN) {
       clipsel();
       bBused=true;
       start_build(sound); // build the chosen unit
       start_build(sound); // invoke build menu again
      }
    } else {
      switch(k) {
	case K1_UP: buildsel--; break;
	case K1_DOWN: buildsel++; break;
	default: break;
      }
    }
   } else if (!bB) {
    switch(k) {
	case K1_RIGHT: sc++; setfsrc(); break;
	case K1_LEFT: sc--; setfsrc(); break;
	case K1_UP: sr--; setfsrc(); break;
	case K1_DOWN: sr++; setfsrc(); break;
	case K1_PAGEUP:
		    if (eedit) {
		      level->wave[sr*level->sizewave+sc].type = '*';
		    } else {
		      if (design) { //build(buildwhat[buildsel],sound); 
		        bY=true;
		      } else heal();
		    }
		    break;
	case K1_PAGEDOWN:
		    if (eedit) {
		      level->wave[sr*level->sizewave+sc].type = '-';
		    } else {
		      if (design) { //build(' ',sound); 
			    bX=true;}
		      else destroy();
		    } break;
	case K1_RSHIFT: changemode(-1,sound); break;
	case K1_RCTRL: changemode(1,sound); break;
	case K1_BACKSPACE:
//	case K1_c: 
	    center_tower_offset(); break;
	default: 
	    if (k>=K1_a && k<=K1_z) quickbuild(k-K1_a,sound);
	    break;
    }
   }
    switch(k) {
	case K1_HOME: 
	    if (eedit) {
	      Enemy &e = level->wave[sr*level->sizewave+sc];
	      e.type = el->types[(el->typenb[e.type]+el->nb_types-1)%el->nb_types];
	    } else {
	      buildmenu=false; redraw_base=true; tinfo_changed=true; buildpos=false; confirmdestroy = false;
	    }
	    break;
	case K1_END: 
	    if (eedit) {
	      Enemy &e = level->wave[sr*level->sizewave+sc];
	      e.type = el->types[(el->typenb[e.type]+el->nb_types+1)%el->nb_types];
	    } else {
	      start_build(sound);
	    }
	    break;
	case K1_SPACE: show_paths = !show_paths; redraw_base=true; break;
//	case K1_s: 
	case K1_LSHIFT: if (speed==1 || speed==3) speed *= 3; else speed=1; redraw_baseinfo=true; break;
	case K1_COMMA: speed /= 2; if (speed < 1) speed=1; redraw_baseinfo=true; break;
	case K1_PERIOD: speed *= 2; if (speed > 9) speed=9; redraw_baseinfo=true; break;
	case K1_0:
	case K1_LALT:
//	case K1_p: 
	    pause(); //if(realtime){if (sound) sound->playmusic(MENUMUSIC);}
	    break;
	default: break;
    }
   clipsel();
  }
}
