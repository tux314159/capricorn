#include <SDL3/SDL.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "objects/noteobj.h"
#include "parser.h"
#include "util.h"

struct Line {
	const char *s, *e;
};

int
parse_chart(struct Chart *chart, const char *in)
{
	const char *p, *c;
	size_t n_lines, line_sz;
	size_t n_notes;
	size_t i;

	c = in;
	n_lines = 0;
	while (*c++)
		if (*c == '\n')
			n_lines++;
	if (*(c - 1) != '\n') /* EOF without newline */
		n_lines++;

	struct Line *lines = xmalloc(n_lines * sizeof(*lines));

	i = 0;
	c = in;
	p = in;
	while (*c) {
		while (*c && *c != '\n')
			c++;
		lines[i++] = (struct Line){.s = p, .e = c};
		p = ++c;
	}

	/* Start parsing the chart contents. */
	if (n_lines < 1)
		return 1;
	line_sz = lines[0].e - lines[0].s;
	if (line_sz < 7) /* chart must have a title */
		return 1;
	if (memcmp(lines[0].s, "CHART", 5))
		return 1;
	chart->title = str_fromraw_n(NULL, lines[0].s + 6, line_sz - 6);

	n_notes = 0;
	for (size_t i = 1; i < n_lines; i++)
		if (lines[i].e - lines[i].s &&
		    (lines[i].s[0] == 'N' || lines[i].s[0] == 'H'))
			n_notes++;

	chart->notes = xmalloc(n_notes * sizeof(*chart->notes));
	chart->n_notes = 0;
	for (size_t i = 1; i < n_lines; i++) {
		struct NoteObjRepr *note;
		if (lines[i].e - lines[i].s == 0)
			continue;
		note = chart->notes + chart->n_notes++;
		switch (lines[i].s[0]) {
		case 'N':
			note->type = NOTEOBJ_TAP;
			note->duration = 0;
			if (sscanf(
					lines[i].s,
					"N %d %d %d %d\n",
					&note->targ_time,
					&note->quadrant,
					&note->n_bounces,
					&note->targ_lane
				) < 4)
				return 1;
			break;
		case 'H':
			note->type = NOTEOBJ_HOLD;
			if (sscanf(
					lines[i].s,
					"H %d %d %d %d %d\n",
					&note->targ_time,
					&note->duration,
					&note->quadrant,
					&note->n_bounces,
					&note->targ_lane
				) < 5)
				return 1;
			break;
		default:
			break;
		}
	}

	free(lines);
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
