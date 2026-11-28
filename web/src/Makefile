
PROGRAM = microbes
OBJECTS = util.o enemy.o level.o text.o board.o sound.o hiscores.o menu.o story.o replay.o main.o
CC = g++

TOOL_PROGRAM=hiscores-tool
TOOL_OBJECTS=util.o hiscores.o hiscores-tool.o

# If you hate warnings under Cygwin use these flags instead
# MY_CFLAGS = -I/usr/local/include/SDL -Dmain=SDL_main -DWIN32 -Uunix -mno-cygwin
MY_CFLAGS = `sdl-config --cflags` -Wall -pedantic -DPANDORA -D__LINUX__ -pipe -mcpu=cortex-a8 -mtune=cortex-a8 -mfpu=neon -ftree-vectorize -mfloat-abi=softfp -fno-rtti -O3 -ggdb
# -ggdb
#0 -ggdb
#3
# -O3
#-O0 -ggdb

#-p
#-fprofile-use
#-fprofile-generate
# -p
#-Os -mthumb

%.o:	%.cpp
	$(CC) -c $(MY_CFLAGS) $< -o $@

all:	$(PROGRAM) $(TOOL_PROGRAM)

$(PROGRAM):	$(OBJECTS)
	$(CC) `sdl-config --libs` -o$(PROGRAM) $(OBJECTS) -lSDL -lSDL_image -lSDL_ttf -lSDL_mixer -L./ -lmySDL_gfx $(MY_CFLAGS)

$(TOOL_PROGRAM):	$(TOOL_OBJECTS)
	$(CC) -o$(TOOL_PROGRAM) $(TOOL_OBJECTS) $(MY_CFLAGS)


#	strip $(PROGRAM)

clean:
	$(RM) *.o
	$(RM) $(PROGRAM)

