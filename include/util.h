#ifndef INCLUDE_UTIL_H
#define INCLUDE_UTIL_H

#include <stddef.h>
#include <stdint.h>

#define DIFF(a, b) ((a) > (b) ? (a) - (b) : (b) - (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

void *
xmalloc(size_t size);

void *
xcalloc(size_t n, size_t size);

void *
xrealloc(void *p, size_t size);

int
ticks_to_ms(int ticks, int fps);

int
ms_to_ticks(int ms, int fps);

#endif
