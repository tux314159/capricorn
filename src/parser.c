#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#include "objects/noteobj.h"
#include "parser.h"

void
parse_line(
	struct NoteObjRepr *out,
	const char *line,
	const struct Config config
)
{
	/* If anything is initialised, everything else is initialised to 0. */
	if (line == NULL)
		SDL_Log("Invalid line input.");

	switch (line[0]) {
	case '#':
	case '\0':
		SDL_Log("Invalid line input.");
		break;

	case 'n':
		sscanf(
			line + 2,
			"%d,%d,%d,%d\n",
			&out->targ_time,
			&out->quadrant,
			&out->n_bounces,
			&out->targ_lane
		);

		if (out->targ_lane > 5) {
			out->type = NOTEOBJ_SECONDARY;
		} else {
			out->type = NOTEOBJ_PRIMARY;
		}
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
}
