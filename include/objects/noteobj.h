#ifndef INCLUDE_NOTEOBJ_H
#define INCLUDE_NOTEOBJ_H

#include <SDL3/SDL_events.h>

#include "config.h"

enum NoteObjType {
	NOTEOBJ_PRIMARY = 1,
	NOTEOBJ_SECONDARY,
};

/* A note just deserialised from a chart. */
struct NoteObjRepr {
	enum NoteObjType type;
	int quadrant;  /* 0 is top left, proceed clockwise */
	int n_bounces; /* only off the side! */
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
	int targ_lane;
	uint64_t targ_time;
	uint64_t hit_delta;
	bool hit;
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
