#include "objects/judgement.h"
#include "appstate.h"
#include "objects/chartplayer.h"
#include "objects/noteobj.h"
#include "util.h"

/* Signal handlers. */

#define DIFF(a, b) ((a) > (b) ? (a) - (b) : (b) - (a))

/*
 * All notes will emit this on keypress. Find the nearest note to judge.
 * Note [Judgement keypress handling]
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * By right, the judgement line should be the one detecting keypresses,
 * and asking for notes, but this gives a convenient way to enumerate all
 * notes, since we don't really have a list of live notes anywhere.
 */
bool
judgement_note_hit_cb(void **judge_, void **note_, void *data_)
{
	struct Judgement *judge = *judge_;
	struct NoteObj *note = *note_;
	struct Appstate *st = ctrl_get_appstate(judge_);
	struct ChartPlayer *player =
		ctrl_get_parent(judge_) ? *ctrl_get_parent(judge_) : NULL;
	uint64_t start_tick = player ? player->start_tick : 0;
	uint64_t time = ticks_to_ms(st->tick - start_tick, st->config.target_fps);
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
