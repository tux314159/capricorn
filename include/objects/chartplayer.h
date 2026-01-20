#ifndef INCLUDE_CHARTPLAYER_H
#define INCLUDE_CHARTPLAYER_H

#include "objects/noteobj.h"

struct Chart {
	char *title;
	size_t n_notes;
	struct NoteObjRepr *notes;
};

struct ChartPlayer {
	struct Chart *chart;
	size_t next_note; /* next note to play */
	uint64_t start_tick;
	struct Object *judge;
};

void
chartplayer_tick(void **player_);

#endif
