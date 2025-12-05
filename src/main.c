#include <stdio.h>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <stdlib.h>

#include "appstate.h"

static int current_sine_sample = 0;

/* This function runs once at startup. */
SDL_AppResult
SDL_AppInit(void **st_, int argc, char *argv[])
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

	if (!SDL_CreateWindowAndRenderer(
			"game",
			640,
			480,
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
		480,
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

	/* Set up st */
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

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult
SDL_AppEvent(void *st, SDL_Event *event)
{
	if (event->type == SDL_EVENT_QUIT) {
		return SDL_APP_SUCCESS; /* end the program, reporting success to the OS.
		                         */
	}
	return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult
SDL_AppIterate(void *st_)
{
	struct Appstate *st = st_;
	/* see if we need to feed the audio stream more data yet.
	   We're being lazy here, but if there's less than half a second queued,
	   generate more. A sine wave is unchanging audio--easy to stream--but for
	   video games, you'll want to generate significantly _less_ audio ahead of
	   time! */
	const int minimum_audio = (8000 * sizeof(float)) /
		2; /* 8000 float samples per second. Half of that. */
	if (SDL_GetAudioStreamQueued(st->audio_stream) < minimum_audio) {
		static float samples[512]; /* this will feed 512 samples each frame
		                              until we get to our maximum. */
		/* generate a 440Hz pure tone */
		for (size_t i = 0; i < SDL_arraysize(samples); i++) {
			const int freq = 440;
			const float phase = current_sine_sample * freq / 8000.0f;
			samples[i] = SDL_sinf(phase * 2 * SDL_PI_F);
			current_sine_sample++;
		}

		/* wrsting around to avoid floating-point errors */
		current_sine_sample %= 8000;

		/* feed the new data to the stream. It will queue at the end, and
		 * trickle out as the hardware needs more data. */
		SDL_PutAudioStreamData(st->audio_stream, samples, sizeof(samples));
	}

	/* we're not doing anything with the renderer, so just blank it out. */
	SDL_RenderClear(st->renderer);
	SDL_RenderTexture(st->renderer, st->sprites.obj_primary, NULL, NULL);
	SDL_RenderPresent(st->renderer);

	return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs once at shutdown. */
void
SDL_AppQuit(void *st, SDL_AppResult result)
{
	/* SDL will clean up the window/renderer for us. */
}
