#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "appstate.h"
#include "objects/judgement.h"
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
	if (!note->hit && note->hit_delta <= JUDGEMENT_BUFFER_BAD &&
	    (!judge->oldest[note->lane] ||
	     note->targ_time < judge->oldest[note->lane]->targ_time)) {
		judge->oldest[note->lane] = note;
	}
	return true;
}

/* This is only ever sent from an already-hit hold note. */
bool
judgement_note_rel_cb(void **judge_, void **note_, void *data_)
{
	struct Judgement *judge = *judge_;
	struct NoteObj *note = *note_;
	assert(note->type == NOTEOBJ_HOLD && note->hit);
	int delta = abs(note->hit_delta - note->duration);
	if (delta <= JUDGEMENT_BUFFER_BAD &&
	    (!judge->oldest[note->lane] ||
	     note->targ_time + note->duration <
	         judge->oldest[note->lane]->targ_time)) {
		judge->oldest[note->lane] = note;
	} else {
		/* Key released prematurely, count as miss straight away. */
		note->missed = true;
	}
	return true;
}

void
judgement_handle_event(void **judge_, SDL_Event *ev)
{
}

void
judgement_tick(void **judge_)
{
	struct Judgement *judge = *judge_;
	for (int i = 0; i < 8; i++) {
		struct NoteObj *note = judge->oldest[i];
		if (!note)
			continue;
		int delta = 100000;
		if (note->type == NOTEOBJ_TAP) {
			note->hit = true;
			delta = note->hit_delta;
		} else if (note->type == NOTEOBJ_HOLD) {
			if (note->hit) {
				note->hold_done = true;
				delta = abs(note->hit_delta - note->duration);
			} else {
				note->hit = true;
				delta = note->hit_delta;
			}
		}
		enum JudgementType j;
		if (delta <= JUDGEMENT_BUFFER_PERFECT)
			j = JUDGEMENT_PERFECT;
		else if (delta <= JUDGEMENT_BUFFER_GOOD)
			j = JUDGEMENT_GOOD;
		else
			j = JUDGEMENT_BAD;
		object_emit_signal(judge_, "judge:note", &j);
		judge->oldest[i] = NULL;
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
		SDL_RenderTexture(st->sdl_renderer, st->sprites.obj_hold, NULL, &rect);
	}
	return 0;
}
