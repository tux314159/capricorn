#ifndef INCLUDE_APPSTATE_H
#define INCLUDE_APPSTATE_H

#include <SDL3/SDL_render.h>
#include <SDL3_mixer/SDL_mixer.h>

#include "config.h"
#include "controller.h"

struct AllSprites {
	SDL_Texture *obj_primary;
	SDL_Texture *obj_primary_miss;
	SDL_Texture *obj_secondary;
	SDL_Texture *obj_secondary_miss;
};

/* Only for use by the actual main loop. */
struct AppstateInternal {
	uint64_t last_tick_time;
	int64_t total_delay;
};

struct Appstate {
	struct AppstateInternal _p;

	struct Config config;
	uint64_t tick;

	SDL_Window *sdl_window;
	SDL_Renderer *sdl_renderer;
	MIX_Mixer *sdl_mixer;
	struct Controller controller;

	struct AllSprites sprites;
	const SDL_DisplayMode *display_mode;
	SDL_FRect window_size;
};

#endif
