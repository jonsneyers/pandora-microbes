#include "enemy.h"

Enemy::Enemy() {type='M'; r=c=0; dr=0; dc=1; hp=-1;}


EnemyLoader::EnemyLoader(char *filename) {
	FILE *fp = fopen(filename, "r");
//	printf("Loading enemy data from %s\n",filename);
	if (!fp) throw Exiter("Enemy data file not found!");
	strcpy(myname,filename);
	char buff[80];
	int nb=0;
	if (!feof(fp)) {
	    fgets(buff, 80, fp);
	    nb = strtol(buff,NULL,10);
	}
	int t;
	nb_types=0;
	typenb['-']=-1;
	typenb['*']=-1;

	for (int i=0; i<nb; i++) {
	    fgets(buff, 80, fp);
	    t = buff[0];
	    typenb[t] = nb_types;
	    types[nb_types] = t;
	    nb_types++;
	    enemy[t].type = t;
	    fgets(name[t], 40, fp);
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
	    enemy[t].hp = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    enemy[t].maxhp = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    enemy[t].speed = strtof(buff,NULL);
	    fgets(buff, 80, fp);
	    enemy[t].bonus = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    enemy[t].aggressive = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    enemy[t].range = strtof(buff,NULL);
	    fgets(buff, 80, fp);
	    enemy[t].unpredictable = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    enemy[t].swimmer = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    enemy[t].flyer = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    enemy[t].berserker = strtol(buff,NULL,10);
	    fgets(buff, 80, fp);
	    if (strtol(buff,NULL,10)==0) sprite[t]=true;
		else sprite[t]=false;
	    fgets(buff, 80, fp);
	    fgets(buff, 80, fp);
	    fgets(buff, 80, fp);
	    
	}
	fclose(fp);
}