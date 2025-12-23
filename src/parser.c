#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#include "parser.h"
#include "objects/noteobj.h"

struct NoteObj *
parse_line(const char *line, const struct Config config)
{
	// If anything is initialised, everything else is initialised to 0
	struct NoteObj *result = NULL;

	// By this point, the first character of the line should be validated.
	if (line == NULL) {
		SDL_Log("Invalid line input.");
		return result;
	}

	struct NoteObjRepr result_repr;

	switch (line[0]) {
	case '#':
	case '\0':
		SDL_Log("Invalid line input.");
		return result;

	case 'n':
		sscanf(
			line + 2,
			"%d,%d,%d,%d\n",
			&result_repr.targ_time,
			&result_repr.quadrant,
			&result_repr.n_bounces,
			&result_repr.targ_lane
		);


		if (result_repr.targ_lane > 5) {
			result_repr.type = NOTEOBJ_SECONDARY;
		} else {
			result_repr.type = NOTEOBJ_PRIMARY;
		}
		result = noteobj_prepare(&result_repr, &config);
		break;

#ifdef HOLD_NOTE_IMPLEMENTED
	case 'h':
		sscanf(
			line + 2,
			"%d,%d,%d,%d,%d\n",
			&result_repr.targ_time,
			&result_repr.quadrant,
			&result_repr.n_bounces,
			&result_repr.targ_lane,
			&result_repr.duration
		);

		if (result->targ_lane > 5) {
			result->type = NOTEOBJ_SECONDARY;
		}
		break;
#endif

	default:
		break;
	}

	return result;
}
