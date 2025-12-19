#ifndef INCLUDE_NOTEOBJ_H
#define INCLUDE_NOTEOBJ_H

#include "appstate.h"
#include "config.h"
#include "render.h"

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
	int spawn_time;
	int targ_time;
	int targ_lane;
};

void
noteobj_prepare(
	struct NoteObj *out,
	struct NoteObjRepr *from,
	const struct Config *config
);

void
noteobj_tick(void **note_, struct Appstate *st, RODestroy destroy_cb);

int
noteobj_render(void **note_, struct Appstate *st);

#endif
