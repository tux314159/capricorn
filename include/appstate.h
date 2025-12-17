#ifndef INCLUDE_APPSTATE_H
#define INCLUDE_APPSTATE_H

#include "noteobj.h"
#include <SDL3/SDL_render.h>

struct AllSprites {
	SDL_Texture *obj_primary;
	SDL_Texture *obj_secondary;
};

/* Only for use by the actual main loop. */
struct AppstateInternal {
	uint64_t last_tick_time;
	int64_t total_delay;
};

struct Appstate {
	SDL_Window *window;
	SDL_Renderer *renderer;
	uint64_t tick;

	struct AllSprites sprites;

	double x, y;
	struct NoteObjCalc note;

	struct AppstateInternal _p;
};

void
appstate_init(struct Appstate *appstate);

#endif
