#include "util.h"
#include <stdlib.h>

void *
xmalloc(size_t size)
{
	void *p = malloc(size);
	if (!p)
		abort();
	return p;
}

void *
xcalloc(size_t n, size_t size)
{
	void *p = calloc(n, size);
	if (!p)
		abort();
	return p;
}

void *
xrealloc(void *p, size_t size)
{
	void *pp = realloc(p, size);
	if (!pp)
		abort();
	return pp;
}

int
ticks_to_ms(int ticks, int fps)
{
	return 1000 * (double)ticks / fps;
}

int
ms_to_ticks(int ms, int fps)
{
	return ((double)ms * fps) / 1000;
}
