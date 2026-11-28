// SDL 1.2 compatibility layer on SDL2 + browser glue for the web port of Pandora Microbes.
#include "sdl12compat.h"
#undef SDL_PollEvent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;
static SDL_Surface *screen = NULL;

SDL_Surface *SDL_SetVideoMode(int w, int h, int bpp, Uint32 flags) {
  // render at the device's real resolution and scale smoothly (phones have 2-3 pixels per CSS pixel)
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
  window = SDL_CreateWindow("Pandora Microbes!", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                            w, h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
  if (!window) return NULL;
  renderer = SDL_CreateRenderer(window, -1, 0);
  if (!renderer) return NULL;
  SDL_RenderSetLogicalSize(renderer, w, h);
  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, w, h);
  screen = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_RGB888);
  return screen;
}

int SDL_Flip(SDL_Surface *s) {
  if (s != screen || !texture) return -1;
  SDL_UpdateTexture(texture, NULL, screen->pixels, screen->pitch);
  SDL_RenderClear(renderer);
  SDL_RenderCopy(renderer, texture, NULL, NULL);
  SDL_RenderPresent(renderer);
#ifdef __EMSCRIPTEN__
  // give the browser a chance to show the frame, even in loops that never call SDL_Delay
  static Uint32 last_yield = 0;
  Uint32 now = SDL_GetTicks();
  if (now - last_yield > 10) { emscripten_sleep(0); last_yield = SDL_GetTicks(); }
#endif
  return 0;
}

SDL_Surface *SDL_DisplayFormat(SDL_Surface *s) {
  SDL_Surface *r = SDL_ConvertSurfaceFormat(s, SDL_PIXELFORMAT_RGB888, 0);
  if (r) SDL_SetSurfaceBlendMode(r, SDL_BLENDMODE_NONE);
  return r;
}

SDL_Surface *SDL_DisplayFormatAlpha(SDL_Surface *s) {
  SDL_Surface *r = SDL_ConvertSurfaceFormat(s, SDL_PIXELFORMAT_ARGB8888, 0);
  if (r) SDL_SetSurfaceBlendMode(r, SDL_BLENDMODE_BLEND);
  return r;
}

// SDL 1.2 semantics: per-surface alpha only applies to surfaces without an alpha channel
int SDL_SetAlpha(SDL_Surface *s, Uint32 flag, Uint8 alpha) {
  if (!s) return -1;
  if (!(flag & SDL_SRCALPHA)) {
    SDL_SetSurfaceBlendMode(s, SDL_BLENDMODE_NONE);
    SDL_SetSurfaceAlphaMod(s, 255);
    return 0;
  }
  SDL_SetSurfaceBlendMode(s, SDL_BLENDMODE_BLEND);
  if (s->format->Amask == 0) SDL_SetSurfaceAlphaMod(s, alpha);
  return 0;
}

void SDL_WM_SetCaption(const char *title, const char *icon) {
  if (window) SDL_SetWindowTitle(window, title);
}
void SDL_WM_SetIcon(SDL_Surface *icon, Uint8 *mask) {
  if (window && icon) SDL_SetWindowIcon(window, icon);
}

#define INJECTED_SCANCODE ((SDL_Scancode)(SDL_NUM_SCANCODES - 1))

static int translate_key(SDL_Keycode k) {
  if (k == SDLK_RETURN || k == SDLK_KP_ENTER) return K1_END;  // Enter acts as the Pandora B button
  if (k >= 0 && k < 128) return k;  // ASCII keys have the same codes
  switch (k) {
    case SDLK_UP: return K1_UP;
    case SDLK_DOWN: return K1_DOWN;
    case SDLK_RIGHT: return K1_RIGHT;
    case SDLK_LEFT: return K1_LEFT;
    case SDLK_INSERT: return K1_INSERT;
    case SDLK_HOME: return K1_HOME;
    case SDLK_END: return K1_END;
    case SDLK_PAGEUP: return K1_PAGEUP;
    case SDLK_PAGEDOWN: return K1_PAGEDOWN;
    case SDLK_RSHIFT: return K1_RSHIFT;
    case SDLK_LSHIFT: return K1_LSHIFT;
    case SDLK_RCTRL: return K1_RCTRL;
    case SDLK_LCTRL: return K1_LCTRL;
    case SDLK_RALT: return K1_RALT;
    case SDLK_LALT: return K1_LALT;
    default: break;
  }
  if (k >= SDLK_F1 && k <= SDLK_F12) return K1_F1 + (k - SDLK_F1);
  return 0;
}

static int mouse_x = -1, mouse_y = -1;
static bool mouse_moved = false;

bool compat_mouse_moved(int *x, int *y) {
  if (!mouse_moved) return false;
  mouse_moved = false;
  *x = mouse_x;
  *y = mouse_y;
  return true;
}

int compat_PollEvent(SDL_Event *e) {
  while (SDL_PollEvent(e)) {
    switch (e->type) {
      case SDL_MOUSEMOTION:
        // the game never saw motion events (they would skip the intros); only remember the position
        if (e->motion.which != SDL_TOUCH_MOUSEID) {
          mouse_x = e->motion.x;
          mouse_y = e->motion.y;
          mouse_moved = true;
        }
        continue;
      case SDL_KEYDOWN:
      case SDL_KEYUP:
        if (e->key.repeat) continue;  // SDL 1.2 had no key repeat unless enabled
        if (e->key.keysym.scancode == INJECTED_SCANCODE) return 1;
        e->key.keysym.sym = translate_key(e->key.keysym.sym);
        if (!e->key.keysym.sym) continue;
        return 1;
      case SDL_MOUSEBUTTONDOWN:
      case SDL_QUIT:
        return 1;
      default:
        continue;  // events the game does not know about
    }
  }
  return 0;
}

// on-screen buttons: inject an SDL 1.2 key code
EMSCRIPTEN_KEEPALIVE void web_key(int sdl1key, int down) {
  SDL_Event e;
  SDL_zero(e);
  e.type = down ? SDL_KEYDOWN : SDL_KEYUP;
  e.key.state = down ? SDL_PRESSED : SDL_RELEASED;
  e.key.keysym.sym = sdl1key;
  e.key.keysym.scancode = INJECTED_SCANCODE;
  SDL_PushEvent(&e);
}

// ---- browser glue ----

#ifdef __EMSCRIPTEN__
EM_ASYNC_JS(void, js_init_fs, (), {
  // IDBFS names its database after the mount point, and all the games on sneyers.info share one
  // origin: give each game its own folder (they used to share '/app/save' and overwrite each
  // other's 'savefile'), and keep the path the game uses as a link.
  FS.mkdir('/microbes-save');
  FS.mount(IDBFS, {}, '/microbes-save');
  FS.symlink('/microbes-save', '/app/save');
  await new Promise((resolve) => FS.syncfs(true, (err) => { if (err) console.warn(err); resolve(); }));
  // persist regularly; cheap when nothing changed
  if (!Module.syncTimer) {
    Module.syncTimer = setInterval(() => FS.syncfs(false, () => {}), 3000);
    window.addEventListener('pagehide', () => FS.syncfs(false, () => {}));
  }
});

// Background music: decoded once per file, looped by an AudioBufferSourceNode (gapless), with fades
// done by a GainNode. All of it runs on the browser's audio thread.
EM_JS(void, js_music_play, (const char *file, int fadein, int volume), {
  const M = Module.music || (Module.music = { cache: new Map(), cur: null, token: 0, volume: 80 / 128 });
  if (!M.ctx) {
    M.ctx = new (window.AudioContext || window.webkitAudioContext)();
    const resume = () => { if (M.ctx.state !== 'running') M.ctx.resume(); };
    ['pointerdown', 'keydown', 'touchend'].forEach((e) => window.addEventListener(e, resume, true));
  }
  M.volume = volume / 128;
  const path = UTF8ToString(file);
  const token = ++M.token;
  if (!M.cache.has(path)) {
    let data;
    try { data = FS.readFile(path); } catch (e) { console.warn('music not found: ' + path); return; }
    M.cache.set(path, M.ctx.decodeAudioData(data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength)));
    // a decoded track takes 10-20 MB: keep only the last few
    while (M.cache.size > 3) M.cache.delete(M.cache.keys().next().value);
  }
  M.cache.get(path).then((buf) => {
    if (token !== M.token) return;  // another track was asked for in the meantime
    const ctx = M.ctx, now = ctx.currentTime;
    const src = ctx.createBufferSource();
    src.buffer = buf;
    src.loop = true;
    const gain = ctx.createGain();
    gain.gain.setValueAtTime(0.0001, now);
    gain.gain.linearRampToValueAtTime(M.volume, now + Math.max(fadein, 10) / 1000);
    src.connect(gain).connect(ctx.destination);
    src.start();
    M.cur = { src, gain };
  }, (e) => console.warn('could not decode ' + path, e));
});
EM_JS(void, js_music_fadeout, (int ms), {
  const M = Module.music;
  if (!M) return;
  M.token++;  // also cancels a track that is still being decoded
  if (!M.cur) return;
  const { src, gain } = M.cur, now = M.ctx.currentTime;
  M.cur = null;
  gain.gain.cancelScheduledValues(now);
  gain.gain.setValueAtTime(gain.gain.value, now);
  gain.gain.linearRampToValueAtTime(0, now + Math.max(ms, 10) / 1000);
  src.stop(now + Math.max(ms, 10) / 1000 + 0.05);
});
EM_JS(void, js_music_volume, (int v), {
  const M = Module.music;
  if (!M) { Module.music = { cache: new Map(), cur: null, token: 0, volume: v / 128 }; return; }
  M.volume = v / 128;
  if (M.cur) {
    const now = M.ctx.currentTime;
    M.cur.gain.gain.cancelScheduledValues(now);
    M.cur.gain.gain.setTargetAtTime(M.volume, now, 0.05);
  }
});

EM_JS(void, js_game_exited, (), { if (Module.onGameExit) Module.onGameExit(); });
EM_JS(void, js_mark_dirty, (), { FS.syncfs(false, () => {}); });

EM_JS(void, js_speak, (const char *msg, const char *voice, int pos, int volume), {
  if (!('speechSynthesis' in window)) return;
  const text = UTF8ToString(msg);
  const v = UTF8ToString(voice);
  const u = new SpeechSynthesisUtterance(text);
  u.lang = v.startsWith('en-us') ? 'en-US' : 'en-GB';
  // eSpeak's voice was robotic: keep it low and a bit fast
  u.pitch = 0.6;
  u.rate = 1.1;
  const m = v.match(/-s([0-9]+)/);
  if (m) u.rate = Math.max(0.5, Math.min(2, parseInt(m[1]) / 160));
  u.volume = Math.max(0, Math.min(1, volume / 128));
  // Don't trust speechSynthesis.speaking: on some phones it never turns false again (or the
  // utterance never starts), which froze the story screen. Track it ourselves, with a time limit.
  const S = Module.speech || (Module.speech = { id: 0, until: 0 });
  const id = ++S.id;
  S.until = performance.now() + 1500 + 90 * text.length / u.rate;
  u.onend = () => { if (S.id === id) S.until = 0; };
  u.onerror = (e) => {
    if (e.error !== 'interrupted' && e.error !== 'canceled') console.warn('speech error: ' + e.error);
    if (S.id === id) S.until = 0;
  };
  // Chrome: pick a voice explicitly (the default can be silent while the list is still loading),
  // keep a reference so the utterance isn't garbage collected, and only cancel when something is
  // playing (cancel() right before speak() sometimes swallows the new utterance).
  const voices = speechSynthesis.getVoices();
  const want = u.lang.toLowerCase();
  u.voice = voices.find((x) => x.lang.toLowerCase().replace('_', '-') === want && x.localService)
         || voices.find((x) => x.lang.toLowerCase().replace('_', '-') === want)
         || voices.find((x) => x.lang.toLowerCase().startsWith('en')) || null;
  S.u = u;
  if (!S.logged) {
    S.logged = true;
    console.log('speech: ' + voices.length + ' voices, using ' + (u.voice ? u.voice.name + ' (' + u.voice.lang + ')' : 'the default voice') + ', volume ' + u.volume);
  }
  if (speechSynthesis.speaking || speechSynthesis.pending) speechSynthesis.cancel();
  speechSynthesis.resume();
  speechSynthesis.speak(u);
});
EM_JS_DEPS(microbes_prompt, "$stringToNewUTF8");
EM_JS(char *, js_prompt_name, (const char *cur), {
  const v = window.prompt('Your name for the highscore list:', UTF8ToString(cur));
  if (v === null) return 0;
  return stringToNewUTF8(v);
});
EM_JS(int, js_page_hidden, (), { return document.hidden ? 1 : 0; });
EM_JS(int, js_speaking, (), { const S = Module.speech; return S && performance.now() < S.until ? 1 : 0; });
EM_JS(void, js_stop_speaking, (), { if (Module.speech) Module.speech.until = 0; if ('speechSynthesis' in window) speechSynthesis.cancel(); });
#endif

bool web_page_hidden() {
#ifdef __EMSCRIPTEN__
  return js_page_hidden();
#else
  return false;
#endif
}

void web_prompt_name(char *buf, int maxlen) {
#ifdef __EMSCRIPTEN__
  char *r = js_prompt_name(buf);
  if (!r) return;
  int j = 0;
  for (int i = 0; r[i] && j < maxlen - 1; i++)
    if (r[i] >= 32 && r[i] < 127) buf[j++] = r[i];  // the fonts are rendered as Latin-1
  buf[j] = 0;
  free(r);
#endif
}

static char music_file[256] = "";
static int music_volume = 80;
struct _Mix_Music *web_music_load(const char *filename) {
  snprintf(music_file, sizeof music_file, "%s", filename);
  return (struct _Mix_Music *)music_file;  // never dereferenced: only used as "there is music"
}
int web_music_play(int fadein_ms) {
#ifdef __EMSCRIPTEN__
  if (music_file[0]) js_music_play(music_file, fadein_ms, music_volume);
#endif
  return 0;
}
int web_music_fadeout(int ms) {
#ifdef __EMSCRIPTEN__
  js_music_fadeout(ms);
#endif
  return 1;
}
int web_music_volume(int v) {
  int old = music_volume;
  if (v >= 0) {
    music_volume = v > 128 ? 128 : v;
#ifdef __EMSCRIPTEN__
    js_music_volume(music_volume);
#endif
  }
  return old;
}

void web_init_filesystem() {
#ifdef __EMSCRIPTEN__
  js_init_fs();
#endif
}
void web_game_exited() {
#ifdef __EMSCRIPTEN__
  js_game_exited();
#endif
}
void web_sync_filesystem() {
#ifdef __EMSCRIPTEN__
  js_mark_dirty();
#endif
}
void web_speak(const char *msg, const char *voice, int pos, int volume) {
#ifdef __EMSCRIPTEN__
  js_speak(msg, voice, pos, volume);
#endif
}
bool web_speaking() {
#ifdef __EMSCRIPTEN__
  return js_speaking();
#else
  return false;
#endif
}
void web_stop_speaking() {
#ifdef __EMSCRIPTEN__
  js_stop_speaking();
#endif
}
