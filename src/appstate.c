#include "appstate.h"
#include <stdlib.h>

void
appstate_init(struct Appstate *appstate)
{
	appstate->window = NULL;
	appstate->renderer = NULL;
	appstate->audio_stream = NULL;
	appstate->sprites.obj_primary = NULL;
	appstate->sprites.obj_secondary = NULL;
}
