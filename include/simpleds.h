#ifndef INCLUDE_SIMPLEDS_H
#define INCLUDE_SIMPLEDS_H

#include <stddef.h>

#ifndef __attribute_warn_unused_result__
#if defined(__GNUC__) || defined(__clang__) || defined(__MINGW32__)
#define __attribute_warn_unused_result__ __attribute__((warn_unused_result))
#endif
#endif

/* See https://github.com/tux314159/queuebench;
 * these are really, really fast. */

struct Queue {
	void **in, **out, **inp, **outp, **base, **base2;
};

void
queue_init(struct Queue *q, size_t size);
void
queue_destroy(struct Queue *q);
void
queue_push(struct Queue *q, void *val);
void *
queue_pop(struct Queue *q);
size_t
queue_len(struct Queue *q);
void
queue_clear(struct Queue *q);

struct Array {
	void **data;
	size_t len;
	size_t _cap;
};

void
array_init(struct Array *arr);
void
array_push(struct Array *arr, void *item);
void *
array_pop(struct Array *arr);
void
array_destroy(struct Array *arr);

typedef char *Str;

Str
str_alloc(void);
void
str_free(Str s);
size_t
str_len(Str s);
size_t
str_relen(Str s);
Str
str_growto(Str s, size_t len) __attribute_warn_unused_result__;
Str str_concat(
	Str restrict dest,
	Str restrict src
) __attribute_warn_unused_result__;
Str
str_concatraw(
	Str restrict dest,
	const char *restrict src
) __attribute_warn_unused_result__;
Str str_merge(
	Str restrict dest,
	Str restrict src
) __attribute_warn_unused_result__;
Str
str_fromraw_n(
	Str restrict s,
	const char *restrict buf,
	size_t n
) __attribute_warn_unused_result__;
Str
str_fromraw(
	Str restrict s,
	const char *restrict buf
) __attribute_warn_unused_result__;
Str
str_dupl(Str s);

#endif
