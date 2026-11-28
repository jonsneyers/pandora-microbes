#ifndef SOUND_H
#define SOUND_H

#include "SDL.h"
#include "SDL_mixer.h"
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