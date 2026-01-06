#ifndef INCLUDE_JUDGEMENT_H
#define INCLUDE_JUDGEMENT_H

#include <SDL3/SDL_events.h>
#include <stdint.h>

#define JUDGEMENT_BUFFER_PERFECT 50
#define JUDGEMENT_BUFFER_GOOD 83
#define JUDGEMENT_BUFFER_BAD 100

enum JudgementType {
	JUDGEMENT_BAD = 0,
	JUDGEMENT_GOOD,
	JUDGEMENT_PERFECT
};

struct Judgement {
	struct NoteObj *oldest[8]; /* nearest note for lane */
};

bool
judgement_note_hit_cb(void **judge_, void **note_, void *data_);

bool
judgement_note_rel_cb(void **judge_, void **note_, void *data_);

void
judgement_tick(void **judgement);

int
judgement_render(void **judgement);

#endif
