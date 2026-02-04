#ifndef INCLUDE_CHARTPLAYER_H
#define INCLUDE_CHARTPLAYER_H

#include "objects/noteobj.h"
#include "simpleds.h"

struct Chart {
	Str title;
	Str music_file;
	size_t n_notes;
	struct NoteObjRepr *notes;
};

struct ChartPlayer {
	struct Chart *chart;
	size_t next_note; /* next note to play */
	int start_tick;
	struct Object *judge;
};

void
chartplayer_tick(void **player_);

#endif
