#ifndef INCLUDE_NOTEOBJ_H
#define INCLUDE_NOTEOBJ_H

enum NoteObjType {
	NOTEOBJ_PRIMARY = 1,
	NOTEOBJ_SECONDARY,
};

struct NoteObj {
	enum NoteObjType type;
	int quadrant;     /* 0 is top left, proceed clockwise */
	int targ_bounces; /* only off the side! */
	int targ_time;
	int targ_lane;
};

struct NoteObjCalc {
	enum NoteObjType type;
	int angle; /* 0-3600 */
	int speed_x;
	int speed_y;
	int targ_lane;
};

#endif
