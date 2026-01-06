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
	if (line == NULL)
		SDL_Log("Invalid line input.");

	switch (line[0]) {
	case '#':
	case '\0':
		SDL_Log("Invalid line input.");
		break;

	case 'n':
		out->type = NOTEOBJ_TAP;
		sscanf(
			line + 2,
			"%d,%d,%d,%d\n",
			&out->targ_time,
			&out->quadrant,
			&out->n_bounces,
			&out->targ_lane
		);
		out->duration = 0;
		break;

	case 'h':
		out->type = NOTEOBJ_HOLD;
		sscanf(
			line + 2,
			"%d,%d,%d,%d,%d\n",
			&out->targ_time,
			&out->quadrant,
			&out->n_bounces,
			&out->targ_lane,
			&out->duration
		);
		break;

	default:
		break;
	}
}
