//
// Created by how-stressful on 06/12/2025.
//

#include "../include/parser.h"
#include <SDL3/SDL.h>

#include <ctype.h>
#include <malloc.h>
#include <stdio.h>

struct NoteObj
parseLine(const char *line)
{
	// If anything is initialised, everything else is initialised to 0
	struct NoteObj result = {.duration = 0};

	// By this point, the first character of the line should be validated.
	if (line == NULL) {
		SDL_Log("Invalid line input.");
		return result;
	}

	switch (line[0]) {
	case '#':
	case '\0':
		SDL_Log("Invalid line input.");
		return result;

	case 'n':
		sscanf(
			line + 2,
			"%d,%d,%d,%d\n",
			&result.targ_time,
			&result.quadrant,
			&result.targ_bounces,
			&result.targ_lane
		);

		if (result.targ_lane > 5) {
			result.type = NOTEOBJ_SECONDARY;
		}
		break;

	case 'h':
		sscanf(
			line + 2,
			"%d,%d,%d,%d,%d,%d\n",
			&result.targ_time,
			&result.quadrant,
			&result.targ_bounces,
			&result.targ_lane,
			&result.duration
		);

		if (result.targ_lane > 5) {
			result.type = NOTEOBJ_SECONDARY;
		}
		break;

	default:
		break;
	}

	return result;
}
