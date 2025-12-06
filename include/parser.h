//
// Created by how-stressful on 06/12/2025.
//
// # Comment
// # Top left: Quadrant 0
// # Top right: Quadrant 1
// # Bottom right: Quadrant 2
// # Bottom left: Quadrant 3
// # Placeholder for hold notes: 4
//
// # Timing groups because lots of songs have BPM changes.
// timing,<bpm>,<time>
//
// # For notes.
// n,<target time>,<quadrant>,<target bounces>,<target lane>
//
// # For hold notes. The second one is also angle, just make sure that it's whatever's vertical. Speed is optional
// h,<target time>,4,<quadrant>,0,<target lane>[,<speed>]


#ifndef CAPR_PARSER_H
#define CAPR_PARSER_H

enum NoteObjType {
	NOTEOBJ_PRIMARY = 1,
	NOTEOBJ_SECONDARY,
};

struct NoteObj {
	enum NoteObjType type;
	int quadrant; /* 0 is top left, proceed clockwise */
	int targ_bounces;
	int targ_time;
	int targ_lane;
	int duration;
};

struct NoteObj
parseLine(const char *line);

#endif // CAPR_PARSER_H
