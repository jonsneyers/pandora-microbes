#include "ui.h"
#include "SDL_gfx/SDL_gfxPrimitives.h"

UIButton ui_button(int x1, int y1, int x2, int y2, int key, const char *label, int icon, int style, bool tiny) {
  UIButton b;
  b.x1 = x1; b.y1 = y1; b.x2 = x2; b.y2 = y2;
  b.key = key; b.label = label; b.icon = icon; b.style = style; b.tiny = tiny;
  return b;
}

void ui_draw_icon(SDL_Surface *s, int icon, int cx, int cy, int n, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
  switch (icon) {
    case ICON_PAUSE:
      boxRGBA(s, cx - n / 2, cy - n / 2, cx - n / 6, cy + n / 2, r, g, b, a);
      boxRGBA(s, cx + n / 6, cy - n / 2, cx + n / 2, cy + n / 2, r, g, b, a);
      break;
    case ICON_PLAY:
      filledTrigonRGBA(s, cx - n / 2 + 1, cy - n / 2, cx - n / 2 + 1, cy + n / 2, cx + n / 2 + 1, cy, r, g, b, a);
      break;
    case ICON_FAST:
      filledTrigonRGBA(s, cx - n / 2 - 1, cy - n / 2 + 1, cx - n / 2 - 1, cy + n / 2 - 1, cx, cy, r, g, b, a);
      filledTrigonRGBA(s, cx, cy - n / 2 + 1, cx, cy + n / 2 - 1, cx + n / 2 + 1, cy, r, g, b, a);
      break;
    case ICON_MENU:
      for (int i = -1; i <= 1; i++)
        boxRGBA(s, cx - n / 2, cy + i * n / 3 - 1, cx + n / 2, cy + i * n / 3 + 1, r, g, b, a);
      break;
    case ICON_LEFT:
      filledTrigonRGBA(s, cx + n / 3, cy - n / 2, cx + n / 3, cy + n / 2, cx - n / 2, cy, r, g, b, a);
      break;
    case ICON_RIGHT:
      filledTrigonRGBA(s, cx - n / 3, cy - n / 2, cx - n / 3, cy + n / 2, cx + n / 2, cy, r, g, b, a);
      break;
    case ICON_AIM:
      circleRGBA(s, cx, cy, n / 2 - 1, r, g, b, a);
      circleRGBA(s, cx, cy, n / 2 - 2, r, g, b, a);
      lineRGBA(s, cx - n / 2 - 2, cy, cx - 2, cy, r, g, b, a);
      lineRGBA(s, cx + 2, cy, cx + n / 2 + 2, cy, r, g, b, a);
      lineRGBA(s, cx, cy - n / 2 - 2, cx, cy - 2, r, g, b, a);
      lineRGBA(s, cx, cy + 2, cx, cy + n / 2 + 2, r, g, b, a);
      break;
    default: break;
  }
}

void ui_draw_button(SDL_Surface *s, Text *text, const UIButton &b) {
  Uint8 fr = 25, fg = 30, fb = 35, fa = 210;     // fill
  Uint8 br = 170, bg = 200, bb = 170, ba = 200;  // border (the game's help-screen green)
  SDL_Color tc = {255, 255, 255};
  switch (b.style) {
    case UI_ACTIVE:  fr = 60;  fg = 140; fb = 90;  fa = 230; br = 190; bg = 255; bb = 190; break;
    case UI_PRIMARY: fr = 35;  fg = 95;  fb = 55;  fa = 230; break;
    case UI_DANGER:  fr = 170; fg = 40;  fb = 25;  fa = 235; br = 255; bg = 160; bb = 120; break;
    case UI_DIM:     fa = 120; ba = 70; tc.r = tc.g = tc.b = 130; break;
  }
  int rad = (b.y2 - b.y1) / 3;
  if (rad > 10) rad = 10;
  roundedBoxRGBA(s, b.x1, b.y1, b.x2, b.y2, rad, fr, fg, fb, fa);
  roundedRectangleRGBA(s, b.x1, b.y1, b.x2, b.y2, rad, br, bg, bb, ba);
  int cx = (b.x1 + b.x2) / 2, cy = (b.y1 + b.y2) / 2;
  if (b.icon == ICON_HELP) {
    text->drawtext_cc("?", s, cx, cy, tc, text->small);
  } else if (b.icon != ICON_NONE && !b.label) {
    int n = (b.y2 - b.y1) / 2;
    ui_draw_icon(s, b.icon, cx, cy, n, tc.r, tc.g, tc.b, 255);
  }
  if (b.label) text->drawtext_cc(b.label, s, cx, cy, tc, b.tiny ? text->tiny : text->small);
}

void ui_draw_arrow(SDL_Surface *s, bool right, int cx, int cy, bool selected, bool enabled) {
  Uint8 a = enabled ? 230 : 70;
  filledCircleRGBA(s, cx, cy, 13, 0, 0, 0, enabled ? 110 : 50);
  circleRGBA(s, cx, cy, 13, 255, 255, selected ? 0 : 255, enabled ? 200 : 60);
  if (selected) ui_draw_icon(s, right ? ICON_RIGHT : ICON_LEFT, cx + (right ? 1 : -1), cy, 12, 255, 255, 150, a);
  else ui_draw_icon(s, right ? ICON_RIGHT : ICON_LEFT, cx + (right ? 1 : -1), cy, 12, 255, 255, 255, a);
}

bool ui_hit(const UIButton &b, int x, int y) {
  return x >= b.x1 && x <= b.x2 && y >= b.y1 && y <= b.y2;
}

int ui_find(const UIButton *bs, int n, int x, int y) {
  for (int i = 0; i < n; i++)
    if (ui_hit(bs[i], x, y)) return i;
  return -1;
}
