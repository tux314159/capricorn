#include "event_handler.h"

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult
handleEvent(void *st, SDL_Event *event)
{
	if (event->type == SDL_EVENT_QUIT) {
		return SDL_APP_SUCCESS; /* end the program, reporting success to the OS.
								 */
	}
	return SDL_APP_CONTINUE; /* carry on with the program! */
}