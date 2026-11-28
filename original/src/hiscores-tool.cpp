#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "hiscores.h"

int main(int argc, char **argv) {
	if (argc<2) {
	    printf("Usage: hiscores-tool <bool> <filename>\n");
	    return 1;
	}
	bool gold=strtol(argv[1],NULL,10);
	Scores s;
	s.initScores(argv[2]);
	printf("%i\n",s.stars(gold));
	
	return 0;
}

