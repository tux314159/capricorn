#ifndef INCLUDE_NOTEOBJ_H
#define INCLUDE_NOTEOBJ_H

/* Time from spawn to judgement, in milliseconds. */
#define NOTEOBJ_TTL 2800

/* Radius of note. */
#define NOTEOBJ_RADIUS 15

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

/* Calculated data of a note, used to draw the note later on. */
struct NoteObjCalc {
	enum NoteObjType type;
	double vel_x;
	double vel_y;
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
noteobj_prepare(struct NoteObjRepr *obj, struct NoteObjCalc *out);

#endif
