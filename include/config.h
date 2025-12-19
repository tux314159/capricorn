/* Global configuration for the whole game. */
#ifndef INCLUDE_CONFIG_H
#define INCLUDE_CONFIG_H

#include "SDL3/SDL_rect.h"

struct Config {
	/* Internal configuration (constants for the UI etc). */
	int target_fps;             /* FPS the game should render at */
	int game_area_w;            /* width of the area (not whole window) */
	int game_area_h;            /* height of the game area (not whole window) */
	int noteobj_radius;         /* radius of a primary note object */
	int noteobj_ttl;            /* time from spawn to reaching judgement area */
	SDL_Point judgement_pos[8]; /* positions of all judgement areas */
	SDL_Point note_spawn;       /* position of note spawn point */
};

#endif
