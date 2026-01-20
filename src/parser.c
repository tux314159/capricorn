#include <SDL3/SDL.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "objects/noteobj.h"
#include "parser.h"

int
parse_chart(struct Chart *chart, const char *in)
{
	const char *p = in, *c = in;
	chart->title = NULL;
	while (*c) {
		do {
			c++;
		} while (*c && *c != '\n');
		size_t sz = p - c;

		if (!chart->title) { /* hack to see if first line lol */
			if (sz - 1 < sizeof("CHART"))
				return 1;
			chart->title = malloc(sz);
			memcpy(chart->title, p, sz - 1);
			chart->title[sz - 1] = '\0';
		} else {
		}
		p = ++c;
	}
	return 0;
}

void
parse_line(
	struct NoteObjRepr *out,
	const char *line,
	const struct Config config
)
{
	switch (line[0]) {
	case 'N':
		out->type = NOTEOBJ_TAP;
		sscanf(
			line,
			"N %d %d %d %d\n",
			&out->targ_time,
			&out->quadrant,
			&out->n_bounces,
			&out->targ_lane
		);
		out->duration = 0;
		break;

	case 'H':
		out->type = NOTEOBJ_HOLD;
		sscanf(
			line,
			"H %d %d %d %d %d\n",
			&out->targ_time,
			&out->duration,
			&out->quadrant,
			&out->n_bounces,
			&out->targ_lane
		);
		break;

	default:
		break;
	}
}
