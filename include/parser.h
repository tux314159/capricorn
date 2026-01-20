#ifndef PARSER_H
#define PARSER_H
#include "config.h"
#include "objects/chartplayer.h"
#include "objects/noteobj.h"

/* All pointer fields are allocated inside this routine. Only the output pointer
 * itself is not allocated. */
int
parse_chart(struct Chart *chart, const char *in);

/**
 * Parse line of noteobj representation
 *
 * Line format:
 * # marks the rest of the line as a comment
 *
 * No spaces allowed before or after commas.
 *
 * Input Fields:
 *
 * Target bounces only includes bounces from the side!
 *
 * Quadrants:\n
 * 0 - Top left,\n
 * 1 - Top right,\n
 * 2 - Bottom left,\n
 * 3 - Bottom right
 *
 * Timing groups:\n
 * t,<bpm>,<time>
 *
 * Speed:\n
 * 1.0 - Normal speed\n
 * >1.0 - Faster than normal speed\n
 * <1.0 - Slower than normal speed\n
 * Example: 2.0 => 2 times the normal speed
 *
 * Notes:\n
 * n,<target time>,<quadrant>,<target bounces>,<target lane>
 *
 * Hold notes:\n
 * h,<target time>,<quadrant>,<target bounces=0>,<target lane>,<speed>
 *
 * Note: Quadrant is ignored, and target bounces = 0 to signify vertical
 * movement. If we decide to implement reflection, we can always change it.
 *
 * @param line Line of text in the note format
 * @param config Appstate configuration, necessary to prepare noteobj
 * @return Pointer to a NoteObj.
 */
void
parse_line(
	struct NoteObjRepr *out,
	const char *line,
	const struct Config config
);

#endif
