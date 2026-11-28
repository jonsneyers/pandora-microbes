#include "story.h"

static const SDL_Color white = {255,255,255};
static const SDL_Color selectedcolor = {255,255,100};
static const SDL_Color black = {0,0,0};

bool Story::draw_briefing(SDL_Surface *surface, Text *text, Sound *sound, Game *game) {
    bool no_redraw=true;
//    SDL_FillRect(surface,NULL,SDL_MapRGB(surface->format,0,0,0));
    SDL_BlitSurface(game->basebg,NULL,surface,NULL);
    char fn[100];
    snprintf(fn,100,"data/briefing/briefing%i",briefing);
    // Yes, this is crappy, it opens the files for each frame (if redraw is needed)
    // Luckily this will be cached by the kernel, so not really a problem...
    FILE *fp = fopen(fn, "r");
    if (!fp) throw Exiter("Briefing not found");
    snprintf(fn,100,"Briefing %i/%i",briefing+1,max_briefing+1);
    text->drawtext(fn,surface,590,2,selectedcolor,text->big);

    int x=50;
    int y=15;
    SDL_Rect re;
    if (briefing == max_briefing) newbriefings=false;
    {
      UIButton b[4];
      int n = briefing_buttons(b);
      for (int i=0; i<n; i++) ui_draw_button(surface,text,b[i]);
    }

    re.w=re.h=GRID;
    game->clock++;
    
    while(!feof(fp)) {
	fgets(fn, 100, fp);
	rmnl(fn);
	if (fn[0]=='*' || fn[0]==']') {
		IMG_Init(IMG_INIT_PNG);
		char imgfn[100];
		snprintf(imgfn,100,"data/briefing/%s",&fn[1]);
		SDL_Surface *img=IMG_Load(imgfn);
		if (!img) throw Exiter("Briefing image not found");
		re.y=y;
		if (fn[0]==']') {
		  re.x=800-x-img->w;
		} else {
		  re.x=400-img->w/2;
		  y += img->h;
		}
		SDL_BlitSurface(img,NULL,surface,&re);
		SDL_FreeSurface(img);
		IMG_Quit();
	} else if (fn[0]=='!' || fn[0]=='?') {
	    re.x=x+20;
	    re.y=y;
	    re.w=re.h=GRID;
	    for (int i=1;i<100;i++) {
		if (fn[i]==0) break;
		Thing t;
		t.type=fn[i];
		game->draw_thing(&re,surface,t,text);
		re.x += 45;
	    }
	    if (fn[0]=='!') y += GRID;
	    else y -= 4;
	} else if (fn[0]=='E' || fn[0]=='e') {
	    re.w=re.h=(fn[0]=='E' ? 90 : GRID);
	    re.x=x+abs(50-(game->clock%101))*re.w/90;
	    re.y=y;
	    for (int i=1;i<100;i++) {
		if (fn[i]==0) break;
		re.x += 20;
		if (fn[i]==' ') continue;
		Enemy e;
		e.type=fn[i];
		e.init(0,0);
		game->el->init(e);
		e.dr=0;
		e.dc=1;
		if (50-(game->clock%101)>0) e.dc=-1;
		game->draw_enemy(&re,surface,e);
		no_redraw=false;
		re.x += re.w;
	    }
	    if (fn[0]=='E') y += re.h;
	} else if (fn[0]=='T') {
	    text->drawtext_c(&fn[1],surface,300,y,white,text->huge);
	    y += 55;
	} else if (fn[0]=='t') {
	    text->drawtext_c(&fn[1],surface,300,y,white,text->story);
	    y += 35;
	} else if (fn[0]=='c') {
	    text->drawtext_c(&fn[1],surface,300,y,white,text->big);
	    y += 32;
	} else if (fn[0]=='r') {
	    text->drawtext_r(&fn[1],surface,800-x,y,white,text->big);
	} else if (fn[0]=='L') {
	    text->drawtext(&fn[1],surface,x,y,white,text->big);
	    y += 32;
	} else if (fn[0]=='l' || fn[0]==' ') {
	    text->drawtext(&fn[1],surface,x,y,white,text->small);
	    y += 22;
	} else if (fn[0]=='f') {
	    text->drawtext(&fn[1],surface,x+100,y,white,text->small);
	    y += 22;
	} else y+= 10;
    }
    fclose(fp);
    //sound->speak(txt[pos],"en-sc+story -s200");
    return no_redraw;
}

int Story::briefing_buttons(UIButton *b) {
    int n = 0;
    b[n++] = ui_button(700,40,740,70,K1_LEFT,NULL,ICON_LEFT,briefing>0?UI_NORMAL:UI_DIM);
    b[n++] = ui_button(752,40,792,70,K1_RIGHT,NULL,ICON_RIGHT,briefing<max_briefing?UI_NORMAL:UI_DIM);
    b[n++] = ui_button(704,440,792,474,K1_END,newbriefings?"Next":"Done",ICON_NONE,UI_PRIMARY);
    return n;
}
int Story::briefing_key(int x, int y) {
    UIButton b[4];
    int n = briefing_buttons(b);
    int i = ui_find(b,n,x,y);
    if (i >= 0) return b[i].key;
    return K1_END;  // a click anywhere else: next page, or done
}

#define LINESEP 70.0
int Story::draw_story(SDL_Surface *surface, Text *text, Sound *sound) {
    if (pos>=maxpos) {pos=-1; return 1;}

//    SDL_FillRect(surface,NULL,SDL_MapRGB(surface->format,0,0,0));
//    SDL_Flip(surface);  // effectively not using double buffer
    float coffset = offset;
    if (offset>LINESEP) coffset=LINESEP;
    boxRGBA(surface,0,0,SCREENWIDTH,SCREENHEIGHT,0,0,0,60);
//    SDL_FillRect(surface,NULL,SDL_MapRGB(surface->format,0,0,0));
    int xoff = 20*sin(fc*M_PI/30);
    for(int i=0; i<maxpos; i++) {
	if (txt[i][0]) {
	  Uint8 c = 255-abs(LINESEP*i-LINESEP*pos)+(i>pos?offset:-offset);
	  if (c<10) c=00;
	  if (c>255) c=255;
	  if (i==pos) c=255;
	  SDL_Color col = {c,c,c};
	  if (i==pos) {
	    col.b = 160+coffset;
	    col.r = ((LINESEP-coffset)*col.r+coffset*col.r*(30+xoff)/50)/LINESEP;
	    col.g = ((LINESEP-coffset)*col.g+coffset*col.r*(30+xoff)/50)/LINESEP;
	  }
	  else {
	    col.r = col.r*(40+xoff)/60;
	    col.g = col.g*(60+xoff)/80;
	  }
	  int mxoff = xoff;
	  if (i%2==0) mxoff = -xoff;
	  if (i==pos)
	    text->drawtext_c(txt[i],surface,400+mxoff+(mxoff>0?-2:2),203+i*LINESEP-offset-pos*LINESEP,black,text->story);
	  text->drawtext_c(txt[i],surface,400+mxoff,200+i*LINESEP-offset-pos*LINESEP,col,text->story);
	}
    }
    if (offset>=LINESEP)  {
     if (sound && !sound->speaking()) {
        offset-=LINESEP; pos++;
        sound->speak(txt[pos],"en-sc+story -s200");
//     } else {
//        offset++;
     }
    }
//    else {
//	offset += 0.5;
//    }
    offset += 1;
    fc++;
//    SDL_Flip(surface);
    return 0;
}
#define LINESEPC 50.0
int Story::draw_credits(SDL_Surface *surface, Text *text, Sound *sound) {
    if (pos>=maxposc) {pos=-1; return 1;}

    SDL_FillRect(surface,NULL,SDL_MapRGB(surface->format,0,0,0));
    SDL_Rect lpos;
    int oposx=offset+LINESEPC*(pos+1);
    if (oposx<0) oposx=0;
    int WIGGLE_X=300*sin(oposx*M_PI/600);
//    int CWIGGLE_X=80*sin(oposx*M_PI/401);
//    lpos.x = 200+WIGGLE_X*sin(oposx*M_PI/11);
//    lpos.y = 80+WIGGLE_X*sin(oposx*M_PI/9);
    lpos.x = 200+WIGGLE_X*sin(oposx*M_PI/99);
    lpos.y =  80+WIGGLE_X*cos(oposx*M_PI/99);
    SDL_SetAlpha(title,SDL_SRCALPHA,150+abs(100*sin(oposx*M_PI/600)));

    SDL_BlitSurface(title,NULL,surface,&lpos);

//    boxRGBA(surface,0,0,SCREENWIDTH,SCREENHEIGHT,0,0,0,60);
//    SDL_Flip(surface);  // effectively not using double buffer
    float coffset = offset;
    if (offset>LINESEPC) coffset=LINESEPC;
    for(int i=0; i<maxposc; i++) {
	if (credits[i][0]) {
	  Uint8 c = 255; //-abs(LINESEPC*i-LINESEPC*pos)+(i>pos?offset:-offset);
	  if (c<10) c=0;
	  if (c>255) c=255;
	  if (i==pos) c=255;
	  SDL_Color col = {c,c,c};
	  if (i==pos) {
	    col.b = 0; //160+coffset;
	  }
	  int mxoff = 0;
//	  const int mxo[10] = {1,2,3,2,1,-1,-2,-3,-2,-1};
//	  int mxoff = (mxo[i%10])*CWIGGLE_X*sin(oposx*M_PI/11)/4;
	  text->drawtext_c(credits[i],surface,400+mxoff+1,200+i*LINESEPC-offset-pos*LINESEPC+1,black,text->story);
	  text->drawtext_c(credits[i],surface,400+mxoff,200+i*LINESEPC-offset-pos*LINESEPC,col,text->story);
	}
    }
    if (offset>=LINESEPC)  {
     if (sound && (!sound->speaking() || credits[pos+1][0]==0)) {
        offset-=LINESEPC; pos++;
        sound->speak(credits[pos],"en-us+credits -s150");
     } else {
        offset++;
     }
    }
    else {
	offset += 1;
    }
    fc++;
//    SDL_Flip(surface);
    return 0;
}

Story::Story() {
    pos = -1;
    offset = 0;
    maxpos = 0;
    fc = 0;
    briefing=0;
    newbriefings=false;
    FILE *fp = fopen("story.txt", "r");
    while(!feof(fp)) {
	fgets(txt[maxpos], 80, fp);
	if (feof(fp)) {txt[maxpos][0]=0; break;}
	for (int i=0; i<80; i++) {
		if (txt[maxpos][i]=='\n') txt[maxpos][i]=0;
		if (txt[maxpos][i]==0) break;
	}
	maxpos++;
    }
    maxposc = 0;
    fp = fopen("credits.txt", "r");
    while(!feof(fp)) {
	fgets(credits[maxposc], 80, fp);
	if (feof(fp)) {credits[maxposc][0]=0; break;}
	for (int i=0; i<80; i++) {
		if (credits[maxposc][i]=='\n') credits[maxposc][i]=0;
		if (credits[maxposc][i]==0) break;
	}
	maxposc++;
    }
    
}