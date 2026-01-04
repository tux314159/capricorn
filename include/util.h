#ifndef INCLUDE_UTIL_H
#define INCLUDE_UTIL_H

#include <stddef.h>
#include <stdint.h>

#define DIFF(a, b) ((a) > (b) ? (a) - (b) : (b) - (a))

void *
xmalloc(size_t size);

void *
xcalloc(size_t n, size_t size);

void
xfree(void *p);

uint64_t
ticks_to_ms(uint64_t ticks, uint64_t fps);

uint64_t
ms_to_ticks(uint64_t ms, uint64_t fps);

#endif
