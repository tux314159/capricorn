#include "appstate.h"
#include "SDL3/SDL_timer.h"

void
appstate_init(struct Appstate *appstate)
{
	appstate->window = NULL;
	appstate->renderer = NULL;
	appstate->tick = 0;
	appstate->sprites.obj_primary = NULL;
	appstate->sprites.obj_secondary = NULL;

	appstate->_p.last_tick_time = SDL_GetTicksNS();
	appstate->_p.total_delay = 0;
}
