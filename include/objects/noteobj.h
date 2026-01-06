#ifndef INCLUDE_NOTEOBJ_H
#define INCLUDE_NOTEOBJ_H

#include <SDL3/SDL_events.h>

#include "config.h"

enum NoteObjType {
	NOTEOBJ_TAP = 1,
	NOTEOBJ_HOLD,
};

/* A note just deserialised from a chart. */
struct NoteObjRepr {
	enum NoteObjType type;
	int quadrant;  /* 0 is top left, proceed clockwise */
	int n_bounces; /* only off the side! */
	int duration;  /* for hold notes only */
	int targ_time;
	int targ_lane;
};

/* A fully-specified note object for rendering. */
struct NoteObj {
	enum NoteObjType type;
	double pos_x;
	double pos_y;
	double vel_x;
	double vel_y;
	int duration;
	int targ_time;
	int lane;
	int hit_delta;
	bool hit;
	bool hold_done;
	bool missed;
};

void
noteobj_from_repr(
	struct NoteObj *dst,
	struct NoteObjRepr *src,
	const struct Config *config
);

void
noteobj_handle_event(void **note_, SDL_Event *ev);

void
noteobj_tick(void **note_);

int
noteobj_render(void **note_);

#endif
