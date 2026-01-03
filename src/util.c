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

void
xfree(void *p)
{
	free(p);
}

uint64_t
ticks_to_ms(uint64_t ticks, uint64_t fps)
{
	return 1000 * (double)ticks / fps;
}

uint64_t
ms_to_ticks(uint64_t ms, uint64_t fps)
{
	return ((double)ms * fps) / 1000;
}
