// Clickable on-canvas buttons for the web port (mouse/touch only play, no Pandora buttons needed).
#pragma once
#include "sdl12compat.h"
#include "text.h"

enum { ICON_NONE, ICON_PAUSE, ICON_PLAY, ICON_FAST, ICON_MENU, ICON_HELP, ICON_LEFT, ICON_RIGHT, ICON_AIM };
enum { UI_NORMAL, UI_ACTIVE, UI_PRIMARY, UI_DANGER, UI_DIM };

// pseudo key for buttons that are handled as a (recorded) click by Game::do_click
#define UIK_GAMECLICK (-1)

struct UIButton {
  int x1, y1, x2, y2;
  int key;            // SDL 1.2 key code this button stands for, or UIK_GAMECLICK
  const char *label;  // may be NULL when there is an icon
  int icon;
  int style;
  bool tiny;          // use the tiny font for the label
};

UIButton ui_button(int x1, int y1, int x2, int y2, int key, const char *label, int icon = ICON_NONE,
                   int style = UI_NORMAL, bool tiny = false);
void ui_draw_button(SDL_Surface *s, Text *text, const UIButton &b);
void ui_draw_icon(SDL_Surface *s, int icon, int cx, int cy, int size, Uint8 r, Uint8 g, Uint8 b, Uint8 a);
// small round arrow used next to adjustable menu values
void ui_draw_arrow(SDL_Surface *s, bool right, int cx, int cy, bool selected, bool enabled);
bool ui_hit(const UIButton &b, int x, int y);
int ui_find(const UIButton *bs, int n, int x, int y);  // index of the button at (x,y), or -1
