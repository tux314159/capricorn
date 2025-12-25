#ifndef CAPRICORN_NOTE_ARENA_H
#define CAPRICORN_NOTE_ARENA_H

#include "objects/noteobj.h"

#define NOTE_ARENA_CAPACITY 3000

struct NoteArena {
	struct NoteObj* note_arena;
	int arena_size;
};

struct NoteArena noteArena_prepare();

int noteArena_size(struct NoteArena* arena);

struct NoteObj* noteArena_next()

#endif