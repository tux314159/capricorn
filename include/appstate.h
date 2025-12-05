#ifndef INCLUDE_APPSTATE_H
#define INCLUDE_APPSTATE_H

#include <SDL3/SDL_render.h>

struct Sprites {
	SDL_Texture *obj_primary;
	SDL_Texture *obj_secondary;
};

struct Appstate {
	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_AudioStream *audio_stream;

	struct Sprites sprites;
};

void
appstate_init(struct Appstate *appstate);

#endif
