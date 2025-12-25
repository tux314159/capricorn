#ifndef INCLUDE_JUDGEMENT_H
#define INCLUDE_JUDGEMENT_H

#include <SDL3/SDL_events.h>
#include <stdint.h>

#define JUDGEMENT_BUFFER_PERFECT 4 /* ticks */
#define JUDGEMENT_BUFFER_GOOD 7

struct JudgeHitEv {
	uint64_t tick;
	int lane;
};

void
judgement_handle_event(void **judgement, SDL_Event *ev);

void
judgement_tick(void **judgement);

int
judgement_render(void **judgement);

#endif
