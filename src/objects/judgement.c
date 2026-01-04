#include "objects/judgement.h"
#include "appstate.h"
#include "objects/noteobj.h"

/* Signal handlers. */

/*
 * All notes will emit this on keypress. Find the nearest note to judge.
 * Note [Judgement keypress handling]
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * By right, the judgement line should be the one detecting keypresses,
 * and asking for notes, but this gives a convenient way to enumerate all
 * eligible notes, since we don't really have a list of those anywhere.
 */
bool
judgement_note_hit_cb(void **judge_, void **note_, void *data_)
{
	struct Judgement *judge = *judge_;
	struct NoteObj *note = *note_;
	uint64_t delta = note->hit_delta;
	if (delta <= JUDGEMENT_BUFFER_BAD &&
	    (!judge->nearest[note->targ_lane] ||
	     delta < judge->nearest[note->targ_lane]->hit_delta)) {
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
		if (judge->nearest[i] && judge->delta[i] < JUDGEMENT_BUFFER_PERFECT) {
			(judge->nearest[i])->hit = true;
			object_emit_signal(judge_, "judge:hit", NULL);
		}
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
