#include "objects/judgement.h"
#include "appstate.h"
#include "objects/noteobj.h"
#include <stdio.h>

/* Signal handlers. */

#define DIFF(a, b) ((a) > (b) ? (a) - (b) : (b) - (a))

bool
judgement_note_hit_cb(void **judge_, void **note_, void *data_)
{
	struct Judgement *judge = *judge_;
	struct NoteObj *note = *note_;
	struct Appstate *st = ctrl_get_appstate(judge_);
	uint64_t time =
		1000 * (double)(st->tick - judge->start_tick) / st->config.target_fps;
	printf("%lu\n", DIFF(time, note->targ_time));
	uint64_t delta = DIFF(time, note->targ_time);
	if (delta <= JUDGEMENT_BUFFER_BAD &&
	    (!judge->nearest[note->targ_lane] ||
	     delta < DIFF(time, judge->nearest[note->targ_lane]->targ_time))) {
		judge->delta[note->targ_lane] = delta;
		judge->nearest[note->targ_lane] = note;
	}
	return true;
}

void
judgement_tick(void **judge_)
{
	struct Judgement *judge = *judge_;
	for (int i = 0; i < 8; i++) {
		if (judge->nearest[i] && judge->delta[i] < JUDGEMENT_BUFFER_PERFECT)
			(judge->nearest[i])->hit = true;
		judge->nearest[i] = NULL;
	}
	return;
}

int
judgement_render(void **judge_)
{
	struct Appstate *st = ctrl_get_appstate(judge_);
	for (int i = 0; i < 8; i++) {
		SDL_FRect rect = {
			.x = st->config.judgement_pos[i].x - st->config.noteobj_radius,
			.y = st->config.judgement_pos[i].y - st->config.noteobj_radius,
			.w = 2 * 15,
			.h = 2 * 15
		};
		SDL_RenderTexture(
			st->sdl_renderer,
			st->sprites.obj_secondary,
			NULL,
			&rect
		);
	}
	return 0;
}
