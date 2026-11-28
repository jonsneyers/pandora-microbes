#ifndef SOUND_H
#define SOUND_H

#include "sdl12compat.h"
#include "SDL_mixer.h"
#ifdef __EMSCRIPTEN__
// Web port: the browser plays the background music itself (Web Audio, on its own audio thread),
// so it keeps playing smoothly and loops sample-exactly even when the game keeps the main
// thread busy. SDL_mixer only mixes the sound effects.
#define Mix_LoadMUS(f) web_music_load(f)
#define Mix_FreeMusic(m) ((void)0)
#define Mix_FadeInMusic(m, loops, ms) web_music_play(ms)
#define Mix_FadeOutMusic(ms) web_music_fadeout(ms)
#define Mix_VolumeMusic(v) web_music_volume(v)
#endif
#include "SDL_thread.h"
#include "util.h"


class Sound {
public:
    Mix_Music *music;
    Mix_Chunk *sounds[255];
    Mix_Chunk *speech;
    char soundpath[80];
    char speechmsg[200];
    int speechvol, fxvol, musicvol;
    bool opened;
    Sound();
    void volume(int musicv, int fx, int speechv);
    void playmusic(const char *filename);
    void playmusic(const char *filename, int fadein);
    void speak(const char *msg);
    void speak(const char *msg,const char *effects);
    void speak(const char *msg,const char *effects, const int pos);
    void playsound(int nb, int pos);
    int loopsound(int nb, int pos);
    void stoploopsound(int c);
    void loadsounds(const char *filename);
    void exit();
    bool speaking();
    bool speakprepare;
private:
    void freesounds();
    SDL_Thread *speakthread;
};


#endif