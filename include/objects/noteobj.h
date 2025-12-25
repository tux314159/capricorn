#ifndef INCLUDE_NOTEOBJ_H
#define INCLUDE_NOTEOBJ_H

#include "config.h"
#include "controller.h"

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
	int hit;
};

struct NoteObj *
noteobj_prepare(struct NoteObjRepr *from, const struct Config *config);

void
noteobj_tick(void **note_, struct ObjSuperMeth *ctx);

int
noteobj_render(void **note_, struct ObjSuperMeth *ctx);

void
judgement_hit_cb(void **note_, void *data);

#endif
