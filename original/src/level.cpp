#include "level.h"


Level::Level(const char *pack, int nb, bool resizeable) {
	char lvlfilename[80];
	snprintf(lvlfilename,80,"levels/%s/level%i",pack,nb);
	//printf("Loading level %i/%i\n",pack,nb);
	FILE *fp = fopen(lvlfilename, "r");
	if (!fp) {
	    //throw Exiter("Level map not found!");
	    loaded=false;
	    nb_e_locs = 1;
	    nb_dests = 1;
	    return;
	}
	loaded=true;
	char buff[80];
	if (!feof(fp)) {
		fgets(title, 80, fp);
		for (int i=0; i<80; i++) {
		    if (title[i]=='\n') title[i]=0;
		    if (title[i]==0) break;
		}
		fgets(buff, 80, fp);
		initgold = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		initp = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		rows = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		cols = strtol(buff,NULL,10);
	}
	if (resizeable) {
          map = std::vector<Thing>(15*25, Thing());
          resizeablelevel=true;
        } else {
          map = std::vector<Thing>(rows*cols, Thing());
          resizeablelevel=false;
        }
	initsize();

	nb_e_locs = 0;
	nb_dests = 0;
	for(int r=0; r<rows; r++) {
		if (feof(fp)) throw Exiter("Level map loading error!");
		fgets(buff, 80, fp);
//		printf("row %i: %s",r,buff);
		for(int c=0; c<cols; c++) {
			m(r,c).type=buff[c];
			m(r,c).origtype=buff[c];
			if (buff[c] == '*') nb_dests++;
			if (buff[c] == 'E') nb_e_locs++;
			m(r,c).r=r;
			m(r,c).c=c;
		}
	}
//	printf("Map loaded\n");
	if (!feof(fp)) {
		fgets(bgmusic, 200, fp);
		for (int i=0; i<200; i++) {
		    if (bgmusic[i]=='\n') bgmusic[i]=0;
		    if (bgmusic[i]==0) break;
		}
		fgets(sounds, 200, fp);
		for (int i=0; i<200; i++) {
		    if (sounds[i]=='\n') sounds[i]=0;
		    if (sounds[i]==0) break;
		}
		fgets(tiles, 200, fp);
		for (int i=0; i<200; i++) {
		    if (tiles[i]=='\n') tiles[i]=0;
		    if (tiles[i]==0) break;
		}
		fgets(bg, 200, fp);
		for (int i=0; i<200; i++) {
		    if (bg[i]=='\n') bg[i]=0;
		    if (bg[i]==0) break;
		}
		fgets(enemy_specs, 200, fp);
		for (int i=0; i<200; i++) {
		    if (enemy_specs[i]=='\n') enemy_specs[i]=0;
		    if (enemy_specs[i]==0) break;
		}
		fgets(techtree, 200, fp);
		for (int i=0; i<200; i++) {
		    if (techtree[i]=='\n') techtree[i]=0;
		    if (techtree[i]==0) break;
		}
		
		fgets(buff, 80, fp);
		numwaves = strtol(buff,NULL,10);
		fgets(buff, 80, fp);
		sizewave = strtol(buff,NULL,10);
	}
//	printf("Loading %i enemy waves of max size %i\n",numwaves,sizewave);
//        wave = std::vector<Enemy>(numwaves*sizewave, Enemy());
	if (numwaves>300) numwaves=300;
        wave = std::vector<Enemy>(300*sizewave, Enemy());


	for(int i=0; i<numwaves; i++) {
//	    printf("wave %i\n",i);
		wavesource[i]=0; // default
		if (feof(fp)) throw Exiter("Level map loading error! (2)");
		fgets(buff, 80, fp);
		int j=0;
		for(j=0; j<sizewave; j++) {
			wave[i*sizewave+j].type=buff[j];
			if (buff[j]=='*') break;
		}
		int ws = strtol(&buff[j+1],NULL,10);
		clip(ws,-2,nb_e_locs);
		wavesource[i]=ws;
	}
//	printf("Loaded waves\n");
	fclose(fp);
//	printf("Done\n");
	invalid.type = -1;
	if (nb>0 && (nb_e_locs == 0 || nb_dests == 0)) { 
	    printf("No spawn or no dest.\n"); loaded=false; return; }

}

void Level::initsize() {
        w = cols*GRID;
        h = rows*GRID;
        x = (SCREENWIDTH-INFOWIDTH)/2 - w/2;
        y = (SCREENHEIGHT-32)/2 - h/2 + 3;
	for(r0=0; r0<rows; r0++)
	  if (y+r0*GRID >= 0) break;
	for(c0=0; c0<cols; c0++)
	  if (x+c0*GRID >= 0) break;
	for(rf=rows-1; rf>0; rf--)
	  if (y+rf*GRID < SCREENHEIGHT-GRID) break;
	for(cf=cols-1; cf>0; cf--)
	  if (x+cf*GRID < SCREENWIDTH-INFOWIDTH-GRID) break;
}


void Level::saveLevel(const char *pack, int nb) {
	char lvlfilename[80];
	snprintf(lvlfilename,80,"levels/%s/level%i",pack,nb);
	printf("Saving level %s/%i\n",pack,nb);
	FILE *fp = fopen(lvlfilename, "w+");
	if (!fp) {
	    throw Exiter("Could not open level file for writing!");
	}
	fprintf(fp,"%s\n",title);
	fprintf(fp,"%i  // initial energy\n",initgold);
	fprintf(fp,"%i  // number of lives\n",initp);
	fprintf(fp,"%i  // number of rows\n",rows);
	fprintf(fp,"%i  // number of columns\n",cols);
	for(int r=0; r<rows; r++) {
		for(int c=0; c<cols; c++) {
//		    if (m(r,c).type == 'E' || m(r,c).type == '*')
		      fprintf(fp,"%c",m(r,c).type);
//		    else
//		      fprintf(fp,"%c",m(r,c).origtype);
		}
		fprintf(fp,"   // row %i\n",r+1);
	}
	fprintf(fp,"%s\n",bgmusic);
	fprintf(fp,"%s\n",sounds);
	fprintf(fp,"%s\n",tiles);
	fprintf(fp,"%s\n",bg);
	fprintf(fp,"%s\n",enemy_specs);
	fprintf(fp,"%s\n",techtree);
	fprintf(fp,"%i  // number of epidemics\n",numwaves);
	fprintf(fp,"%i  // max number of microbes per epidemic\n",sizewave);
	for(int i=0; i<numwaves; i++) {
		for(int j=0; j<sizewave; j++) {
		    fprintf(fp,"%c",wave[i*sizewave+j].type);
		    if (wave[i*sizewave+j].type == '*') break;
		}
		fprintf(fp," %i  // epidemic %i\n",wavesource[i],i+1);
	}
	fclose(fp);
}


void Level::initpaths(ThingLoader *tl) {
//	printf("Level loaded, computing paths... \n");
	nb_e_locs = 0;
	nb_dests = 0;
	for(int r=0; r<rows; r++) {
	  for(int c=0; c<cols; c++) {
	    m(r,c).r=r;
	    m(r,c).c=c;
	    if (!tl->exists[m(r,c).type]) {
		printf("Unknown tile in map: %c", (char) m(r,c).type);
		throw Exiter("Unknown tile");
	    }
	    if (tl->istower[m(r,c).type]) m(r,c).origtype = ' ';
	    if (m(r,c).type == '*') {
		m(r,c).origtype = ' ';
		destr[nb_dests]=r;
		destc[nb_dests++]=c;
		m(r,c).hp = initp;
	    }
	    if (m(r,c).type == 'E') {
		m(r,c).origtype = ' ';
		e_initr[nb_e_locs]=r;
		e_initc[nb_e_locs++]=c;
		m(r,c).hp = nb_e_locs;
	    }
	  }
	}
	compute_paths(tl);
//	printf("ok\n");
	for(int r=0; r<rows; r++) {
	  for(int c=0; c<cols; c++) {
	    if (m(r,c).type != '*' && m(r,c).type != 'E')
	      m(r,c).hp=tl->initial_hp[m(r,c).type];
	    m(r,c).odr = m(r,c).dr;
	    m(r,c).odc = m(r,c).dc;
	    m(r,c).osdr = m(r,c).sdr;
	    m(r,c).osdc = m(r,c).sdc;
	  }
	}
}

bool operator< (const Thing& lhs, const Thing& rhs) {
	return lhs.dist > rhs.dist;
}

#define SQRT2 1.41421356
#define SQRT5 2.2360679785
// clockwise from north + 8 extra dirs
#define NBDIRS 16
static const int nb_dr[NBDIRS] = {-1,-1,0,1,1,1,0,-1,-2,-1,1,2,2,1,-1,-2};
static const int nb_dc[NBDIRS] = {0,1,1,1,0,-1,-1,-1,1,2,2,1,-1,-2,-2,-1};
static const float nb_d[NBDIRS] = {1,SQRT2,1,SQRT2,1,SQRT2,1,SQRT2,SQRT5,SQRT5,SQRT5,SQRT5,SQRT5,SQRT5,SQRT5,SQRT5};

void Level::compute_paths(ThingLoader *tl) {
    compute_paths(true,true,tl);
    compute_paths(true,false,tl);
    compute_paths(false,true,tl);
    compute_paths(false,false,tl);
}
void Level::compute_paths(bool mutated, bool swimmer, ThingLoader *tl) {
    if (!loaded) throw Exiter("Computing paths for not loaded level");
    for(unsigned int i=0; i<map.size(); i++) {
	map[i].dist = INFDIST;
    }
//    printf("compute_paths(%i,%i)",mutated,swimmer);
    std::priority_queue<Thing> q;
    int r;
    int c;
    Thing t;
    for(int i=0; i<nb_dests; i++) {
      r = destr[i];
      c = destc[i];
      t =  m(r,c);
      t.dist = 0;
      q.push(t);
    }
    int avoid_inf_loop = 0;
    while(!q.empty()) {
        if (avoid_inf_loop++ > 20000) throw Exiter("Invalid level, something wrong.");
	t = q.top();
	q.pop();
	r = t.r;
	c = t.c;
	if (t.dist > m(t.r,t.c).dist) continue;
	for (int i=0; i<NBDIRS; i++) {
	    int nr = r+nb_dr[i];
	    int nc = c+nb_dc[i];
	    if (nr < 0 || nc < 0 || nr >= rows || nc >= cols) continue;
	    float ndist = t.dist + nb_d[i]*(1-tl->bonus[t.type])*(1-tl->bonus[m(nr,nc).type])
			    *(1+mutated*m(nr,nc).mdmg);
	    if (ndist >= m(nr,nc).dist) continue;
	    if (!canwalk(tl,swimmer,nr,nc)) continue;
	    if (nb_dr[i] && nb_dc[i]) { // diagonal: need free space
		if (!canwalk(tl,swimmer,r,nc) || !canwalk(tl,swimmer,nr,c)) continue;
		if (!canwalk(tl,swimmer,r,(nc+c)/2) || !canwalk(tl,swimmer,(nr+r)/2,c)) continue;
		if (!canwalk(tl,swimmer,nr,(nc+c)/2) || !canwalk(tl,swimmer,(nr+r)/2,nc)) continue;
	    }
	    m(nr,nc).dist = ndist;
	    if (mutated) {
	     if (swimmer) {
	      m(nr,nc).msdr = -nb_dr[i];
	      m(nr,nc).msdc = -nb_dc[i];
	     } else {
	      m(nr,nc).mdr = -nb_dr[i];
	      m(nr,nc).mdc = -nb_dc[i];
	     }
	    } else {
	     if (swimmer) {
	      m(nr,nc).sdr = -nb_dr[i];
	      m(nr,nc).sdc = -nb_dc[i];
	     } else {
	      m(nr,nc).dr = -nb_dr[i];
	      m(nr,nc).dc = -nb_dc[i];
	     }
	    }
	    q.push(m(nr,nc));
	}
    }
}




ThingLoader::ThingLoader(char *filename) {
	FILE *fp = fopen(filename, "r");
//	printf("Loading thing data from %s\n",filename);
	if (!fp) throw Exiter("Thing data file not found!");
	strcpy(myname,filename);
	char buff[120];
	char *rbuff;
	char *rrbuff;
	int nb=0;
	nb_towers=0;
	if (!feof(fp)) {
	    fgets(buff, 80, fp);
	    nb = strtol(buff,NULL,10);
	}
	fgets(buff, 80, fp);
	ibs = 0;
	for (int i=0; i<20; i++) {
	    if (buff[i]=='\n' || buff[i] == '*') break;
	    ib[i]=buff[i];
	    ibs++;
	}
	fgets(buff, 80, fp);
	ldibs = 1;
	ldib[0]=' ';
	for (int i=0; i<20; i++) {
	    if (buff[i]=='\n' || buff[i] == ' ') break;
	    ldib[i+1]=buff[i];
	    ldibs++;
	}
	for (int i=0; i<128; i++) exists[i]=false;
	int t;
	for (int i=0; i<nb; i++) {
//	    printf("Loading thing %i\n",i);
	    if (feof(fp)) throw Exiter("Unexpected file end in thing data");
	    fgets(buff, 80, fp);
	    t = buff[0];
//	    printf("Thing: %c\n",t);
	    exists[t]=true;
	    if (feof(fp)) throw Exiter("Unexpected file end in thing data (2)");
	    fgets(name[t], 40, fp);
	    if (feof(fp)) throw Exiter("Unexpected file end in thing data (3)");
	    for (int i=0; i<40; i++) {
		    if (name[t][i]=='\n') name[t][i]=0;
		    if (name[t][i]==0) break;
	    }
	    fgets(desc[t], 80, fp);
	    for (int i=0; i<80; i++) {
		    if (desc[t][i]=='\n') desc[t][i]=0;
		    if (desc[t][i]==0) break;
	    }
	    fgets(buff, 80, fp);
	    initial_hp[t] = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    canbuild[t] = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    int cw = strtol(buff,NULL,10);
	    if (cw == -1) { cw = 0; onlyhitswalk[t]=true;}
	    else {onlyhitswalk[t]=false;}
	    canwalk[t] = cw;
	    fgets(buff, 80, fp);
	    cw = strtol(buff,NULL,10);
	    if (cw == -1) { cw = 0; onlyhitsswim[t]=true;}
	    else {onlyhitsswim[t]=false;}
	    canswim[t] = cw;
	    fgets(buff, 80, fp);
	    istower[t] = strtol(buff,NULL,10);
	    if (istower[t]) nb_towers++;
	    fgets(buff, 80, fp);
	    can_upgrade[t] = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    upgradenb[t] = 0;
	    for (int i=0; i<20; i++) {
		if (buff[i]=='\n' || buff[i] == '*') break;
		upgrade[t][i]=buff[i];
		upgradenb[t]++;
	    }
	    fgets(buff, 80, fp);
	    brange[t] = strtof(buff,NULL);
	    fgets(buff, 80, fp);
	    bdmg[t] = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    cost[t] = strtol(buff,NULL,10);
	    buildingtime[t] = cost[t]/2;
	    fgets(buff, 80, fp);
	    sell_value[t] = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    bs[t] = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    bhealing[t] = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    bslowing[t] = strtof(buff,NULL);
	    fgets(buff, 80, fp);
	    bboosting[t] = strtof(buff,NULL);
	    fgets(buff, 80, fp);
	    bonus[t] = strtof(buff,NULL);
	    fgets(buff, 80, fp);
	    maxmode[t] = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    regen[t] = strtol(buff,NULL,10);
	    fgets(buff, 120, fp);
	    if (buff[0] != '-') {
	      blocks_enemy_attacks[t] = strtol(buff,&rbuff,10);
	      blocks_tower_attacks[t] = strtol(rbuff,&rrbuff,10);
	      mintargetmaxhp[t] = strtol(rrbuff,&rbuff,10);
	      memory[t] = strtol(rbuff,&rrbuff,10);
	      expfactor[t]= strtof(rrbuff,NULL);
	    } else {
	      blocks_enemy_attacks[t] = false;
	      blocks_tower_attacks[t] = false;
	      mintargetmaxhp[t] = 0;
	      memory[t] = false;
	      expfactor[t] = 0;
	    }
//	    printf("Item %c: hp=%i, cost=%i, %i upgrade options\n",t,initial_hp[t],cost[t],upgradenb[t]);
	}
	for (int i=0; i<ibs; i++)
	    compute_totalcost(ib[i],0);
}

void ThingLoader::compute_totalcost(int t, int c) {
    c += cost[t];
    totalcost[t]=c;
    if (can_upgrade[t])
	for (int i=0; i<upgradenb[t]; i++)
	    compute_totalcost(upgrade[t][i], c);
}
