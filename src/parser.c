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
extract_line(Str *dst, const struct Line *line, const char *name)
{
	size_t line_sz, name_sz;
	line_sz = line->e - line->s;
	name_sz = strlen(name);
	if (line_sz < name_sz + 2) /* space + data */
		return 1;
	if (memcmp(line->s, name, name_sz))
		return 1;
	*dst = str_fromraw_n(NULL, line->s + name_sz + 1, line_sz - name_sz - 1);
	return 0;
}

int
parse_chart(struct Chart *chart, const char *in)
{
	const char *p, *c;
	size_t n_lines;
	size_t n_notes;
	size_t i;

	c = in;
	n_lines = 0;
	do {
		if (*c == '\n')
			n_lines++;
	} while (*++c);
	if (*(c - 1) != '\n') /* EOF without newline */
		n_lines++;
	struct Line *lines = xmalloc(n_lines * sizeof(*lines));

	i = 0;
	c = in;
	p = in;
	do {
		while (*c && *c != '\n')
			c++;
		lines[i++] = (struct Line){.s = p, .e = c};
		p = c + 1;
	} while (*++c);

	/* Start parsing the chart contents. */
	if (n_lines < 2)
		return 1;
	if (extract_line(&chart->title, lines + 0, "CHART") ||
	    extract_line(&chart->music_file, lines + 1, "MUSIC"))
		return 1;

	n_notes = 0;
	for (size_t i = 2; i < n_lines; i++)
		if (lines[i].e - lines[i].s &&
		    (lines[i].s[0] == 'N' || lines[i].s[0] == 'H'))
			n_notes++;

	chart->notes = xmalloc(n_notes * sizeof(*chart->notes));
	chart->n_notes = 0;
	for (size_t i = 2; i < n_lines; i++) {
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
