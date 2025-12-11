#ifndef INCLUDE_APPSTATE_H
#define INCLUDE_APPSTATE_H

#include <SDL3/SDL_render.h>

static int current_sine_sample = 0;

struct AllSprites {
	SDL_Texture *obj_primary;
	SDL_Texture *obj_secondary;
};

struct Appstate {
	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_AudioStream *audio_stream;

	struct AllSprites sprites;
};

void
appstate_init(struct Appstate *appstate);

#endif
