#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <stdlib.h>

#include "appstate.h"
#include "update.h"
#include "event_handler.h"

SDL_AppResult
init(void **st_, int argc, char *argv[]);

void
quit(void *st, SDL_AppResult result);

int
main(int argc, char *argv[])
{
	void *gamestate;
	init(&gamestate, argc, argv);

	SDL_AppResult result = SDL_APP_CONTINUE;
	while (result == SDL_APP_CONTINUE) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			result = handleEvent(gamestate, &event);

			if (result != SDL_APP_CONTINUE) {
				goto terminate;
			}
		}

		result = update(gamestate);
	}

terminate:
	quit(gamestate, result);

	return 0;
}

/* This function runs once at startup. */
SDL_AppResult
init(void **st_, int argc, char *argv[])
{
	SDL_Window *window = NULL;
	SDL_Renderer *renderer = NULL;
	SDL_AudioStream *audio_stream = NULL;
	SDL_AudioSpec spec;

	SDL_SetAppMetadata("Rhythm game", "1.0", "");

	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
		SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!MIX_Init()) {
		SDL_Log("Couldn't initialise SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!SDL_CreateWindowAndRenderer(
			"game",
			640,
			640,
			SDL_WINDOW_RESIZABLE,
			&window,
			&renderer
		)) {
		SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}
	SDL_SetRenderLogicalPresentation(
		renderer,
		640,
		640,
		SDL_LOGICAL_PRESENTATION_LETTERBOX
	);

	/* We're just playing a single thing here, so we'll use the simplified
	   option. We are always going to feed audio in as mono, float32 data at
	   8000Hz. The stream will convert it to whatever the hardware wants on the
	   other side. */
	spec.channels = 1;
	spec.format = SDL_AUDIO_F32;
	spec.freq = 8000;
	audio_stream = SDL_OpenAudioDeviceStream(
		SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
		&spec,
		NULL,
		NULL
	);
	if (!audio_stream) {
		SDL_Log("Couldn't create audio stream: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	/* SDL_OpenAudioDeviceStream starts the device paused. You have to tell it
	 * to start! */
	SDL_ResumeAudioStreamDevice(audio_stream);

	/* Set up appstate */
	*st_ = malloc(sizeof(struct Appstate));
	struct Appstate *st = *st_;
	appstate_init(st);
	st->window = window;
	st->renderer = renderer;
	st->audio_stream = audio_stream;
	st->sprites.obj_primary = IMG_LoadTexture(renderer, "assets/obj_hit.png");
	st->sprites.obj_secondary =
		IMG_LoadTexture(renderer, "assets/obj_hit2.png");

	return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void
quit(void *st, SDL_AppResult result)
{
	/* The OS cleans everything else up for us. */
	SDL_Quit();
	MIX_Quit();
}
