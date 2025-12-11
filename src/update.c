#include "update.h"
#include "appstate.h"

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult
update(void *st_)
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
			const float phase = (float)(current_sine_sample * freq) / 8000.0f;
			samples[i] = SDL_sinf(phase * 2 * SDL_PI_F);
			current_sine_sample++;
		}

		/* wrsting around to avoid floating-point errors */
		current_sine_sample %= 8000;

		/* feed the new data to the stream. It will queue at the end, and
		 * trickle out as the hardware needs more data. */
		SDL_PutAudioStreamData(st->audio_stream, samples, sizeof(samples));
	}

	SDL_SetRenderDrawColor(st->renderer, 69, 42, 128, 255);
	/* we're not doing anything with the renderer, so just blank it out. */
	SDL_RenderClear(st->renderer);
	/* TODO: judgement areas, 4+2 */
	SDL_RenderPresent(st->renderer);

	return SDL_APP_CONTINUE; /* carry on with the program! */
}