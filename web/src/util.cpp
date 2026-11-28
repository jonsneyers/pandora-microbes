#include "util.h"

Exiter::Exiter(std::string m)
{
	message = m;
}


void clip(int &x, int l, int u) {
    if (x>u) x = u;
    if (x<l) x = l;
}
void clip(float &x, float l, float u) {
    if (x>u) x = u;
    if (x<l) x = l;
}
void rmnl(char *s) {
	for (int i=0; i<200; i++) {
	    if (s[i]=='\n') s[i]=0;
	    if (s[i]==0) break;
	}
}

