#include "sound.h"

Sound::Sound() {
    opened=false;
    if (Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,
#ifdef __EMSCRIPTEN__
                      8192  // the browser runs the audio callback on the busy main thread
#else
                      4096
#endif
                      )<0) {
	    printf("Could not open audio\n");
	    return;
	    //throw Exiter("Could not open audio");
    }
    opened=true;

/*    int j;
    const int total = Mix_GetNumChunkDecoders();
    for (j = 0; j < total; j++)
       printf("Supported chunk decoder: [%s]\n", Mix_GetChunkDecoder(j));

    const int totalm = Mix_GetNumMusicDecoders();
    for (j = 0; j < totalm; j++)
       printf("Supported music decoder: [%s]\n", Mix_GetMusicDecoder(j));
*/
    Mix_AllocateChannels(16);
    Mix_ReserveChannels(1);
    music = Mix_LoadMUS(MENUMUSIC);
    if (!music) throw Exiter("Could not load music");
	
    for (int i=0; i < 255; i++)
	    sounds[i] = NULL;
	
    Mix_Volume(-1,80);
    Mix_Volume(0,80);
    Mix_VolumeMusic(80);
    musicvol=80;
//    Mix_FadeInMusic(music, -1, 2000);
    speech = NULL;
    speakthread = NULL;
    speakprepare = false;
    soundpath[0]=0;
    loadsounds("data/sounds/");
}

void Sound::volume(int musicv, int fx, int speechv) {
	Mix_Volume(-1,fx);
	Mix_Volume(0,speechv);
	Mix_VolumeMusic(musicv);
	if (musicvol==0 && musicv>0) {
	    musicvol=musicv;
	    playmusic(MENUMUSIC);
	}
	if (musicv==0 && musicvol>0 && music) {
	    Mix_FadeOutMusic(1000);
	    Mix_FreeMusic(music);
	    music = NULL;
	}
	speechvol = speechv;
	musicvol = musicv;
	fxvol = fx;
}
void Sound::freesounds() {
	for (int i=0; i < 255; i++)
		if(sounds[i]) Mix_FreeChunk(sounds[i]);
}

void Sound::loadsounds(const char* filename) {
	if (!strcmp(soundpath,filename)) return; // already loaded
	char f[300];
	freesounds();
	//strcpy(f,filename); strcat(f,"spawn.wav");
	//sounds[0] = Mix_LoadWAV(f);
	//strcpy(f,filename); strcat(f,"shoot.wav");
	//sounds[1] = Mix_LoadWAV(f);
	//strcpy(f,filename); strcat(f,"killed.wav");
	//sounds[2] = Mix_LoadWAV(f);
	//Mix_VolumeChunk(sounds[2],15);
	//strcpy(f,filename); strcat(f,"aim.wav");
	//sounds[3] = Mix_LoadWAV(f);
	//strcpy(f,filename); strcat(f,"shootE.mp3");
	//sounds[4] = Mix_LoadWAV(f);
	strcpy(f,filename); strcat(f,"expl.ogg");
	sounds[5] = Mix_LoadWAV(f);
	strcpy(f,filename); strcat(f,"wrong.ogg");
	sounds[6] = Mix_LoadWAV(f);
	strcpy(f,filename); strcat(f,"modeswitch.ogg");
	sounds[7] = Mix_LoadWAV(f);
	strcpy(f,filename); strcat(f,"won.ogg");
	sounds[8] = Mix_LoadWAV(f);
	strcpy(f,filename); strcat(f,"lost.ogg");
	sounds[9] = Mix_LoadWAV(f);
	strcpy(f,filename); strcat(f,"build.ogg");
	sounds[10] = Mix_LoadWAV(f);

	for (int i='A'; i<='Z'; i++) {
		snprintf(f,300,"%sshoot%c.ogg",filename,(char)i);
		sounds[i] = Mix_LoadWAV(f);
	}
	for (int i='a'; i<='z'; i++) {
		snprintf(f,300,"%sshoot%c.ogg",filename,(char)i);
		sounds[i] = Mix_LoadWAV(f);
	}
	for (int i='A'; i<='Z'; i++) {
		snprintf(f,300,"%senemy%c.ogg",filename,(char)i);
		sounds[i+128] = Mix_LoadWAV(f);
	}
	for (int i='a'; i<='z'; i++) {
		snprintf(f,300,"%senemy%c.ogg",filename,(char)i);
		sounds[i+128] = Mix_LoadWAV(f);
	}
	if (!sounds['T']) throw Exiter("Could not load sound fx");
//	for (int i=0; i < 6; i++)
//		if (!sounds[i]) throw Exiter("Could not load sound fx");

/*
    for (int i=0; i<255; i+=3) {
	Mix_SetPanning(MIX_CHANNEL_POST,254-i,i);
	SDL_Delay(100);
    }
    */
	strcpy(soundpath,filename);
}

// pos=0 : left; pos = 254 : right
void Sound::playsound(int nb, int pos) {
    if (sounds[nb] && fxvol>0) {
//	printf("Playing sound at pos %i\n",pos);
	int c = Mix_GroupAvailable(-1);
//	if (c == -1) throw Exiter("Couldn't play sound");
	if (c == -1) return;
//	if (!Mix_SetPanning(c, (254-pos)*fxvol/128, pos*fxvol/128)) throw Exiter("Couldn't set panning");
	if (!Mix_SetPanning(c, (254-pos), pos)) throw Exiter("Couldn't set panning");
	c = Mix_PlayChannel(c, sounds[nb], 0);
    }
}
int Sound::loopsound(int nb, int pos) {
    if (sounds[nb] && fxvol>0) {
	int c = Mix_GroupAvailable(-1);
	if (c == -1) return -1;
//	if (c == -1) throw Exiter("Couldn't play sound");
	if (!Mix_SetPanning(c, 254-pos, pos)) throw Exiter("Couldn't set panning");
	c = Mix_PlayChannel(c, sounds[nb], -1);
	return c;
    }
    return -1;
}
void Sound::stoploopsound(int c) {
	Mix_FadeOutChannel(c,200);
}
void Sound::playmusic(const char *filename, int fadein) {
    if (music) {
    Mix_FadeOutMusic(1000);
//    SDL_Delay(500);
    Mix_FreeMusic(music);
    music = NULL;
    }
    Mix_FadeOutChannel(-1,500);
    if (musicvol>0) {
//    printf("Loading music: %s\n",filename);
    music = Mix_LoadMUS(filename);
    if (!music) throw Exiter("Could not load music");
//    printf("Music loaded\n");
    Mix_FadeInMusic(music, -1, fadein);
    }
}
void Sound::playmusic(const char *filename) {
    playmusic(filename,2000);
}
int do_speak(void *sound) {
    Sound *s = (Sound *) sound;
    system(s->speechmsg);
    Mix_FreeChunk(s->speech);
    s->speech=Mix_LoadWAV("/tmp/microbes_tmp.wav");
    Mix_Volume(0,s->speechvol);
    Mix_PlayChannel(0, s->speech, 0);
    s->speakprepare=false;
    return 0;
}
void Sound::speak(const char *msg, const char *effects, const int pos) {
#ifdef __EMSCRIPTEN__
    if (speechvol==0) return;
    if (msg[0]==0) return;
    web_speak(msg, effects, pos, speechvol);
    return;
#endif
    if (speechvol==0) return;
    if (msg[0]==0) return;
    if (Mix_Playing(0)) {
	Mix_FadeOutChannel(0,100);
    }
    snprintf(speechmsg,250,"./speak -v%s -w /tmp/microbes_tmp.wav \"%s\"",effects,msg);
    if (speakthread) SDL_WaitThread(speakthread, NULL);
    speakprepare=true;
    if (pos != 127)
      Mix_SetPanning(0, (254-pos), pos);
    else
      Mix_SetPanning(0, 255, 255);
    speakthread = SDL_CreateThread(do_speak, "speak", this);
}
void Sound::speak(const char *msg, const char *effects) {
    speak(msg,effects,127);
}
void Sound::speak(const char *msg) {
    speak(msg,"en-sc");
}
bool Sound::speaking() {
#ifdef __EMSCRIPTEN__
    return web_speaking();
#endif
    if (Mix_Playing(0)) return true;
    if (speakprepare) return true;
    return false;
}
void Sound::exit() {
#ifdef __EMSCRIPTEN__
    web_stop_speaking();
#endif
    while (speakprepare) SDL_Delay(100);
	Mix_FadeOutMusic(1000);
        Mix_FadeOutChannel(-1,1000);
	Mix_FreeMusic(music);
	freesounds();
	Mix_FreeChunk(speech);
	Mix_CloseAudio();
}