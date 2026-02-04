#ifndef PARSER_H
#define PARSER_H
#include "objects/chartplayer.h"

/* All pointer fields are allocated inside this routine. Only the output pointer
 * itself is not allocated. */
int
parse_chart(struct Chart *chart, const char *in);

#endif
