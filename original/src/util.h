#ifndef UTIL_H
#define UTIL_H
#include <string>

#define FPS 30
#define SCREENWIDTH 800
#define SCREENHEIGHT 480

#define MAX_LEVELPACKS 20
#define SELF_MADE 0
#define MENUMUSIC "data/music/menu.ogg"

//! exception class
class Exiter
{
public:
	std::string message;
	Exiter(std::string m);
};


void clip(int &x, int l, int u);
void clip(float &x, float l, float u);
void rmnl(char *s);

#endif

