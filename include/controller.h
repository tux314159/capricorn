#ifndef INCLUDE_CONTROLLER_H
#define INCLUDE_CONTROLLER_H

#include <stddef.h>
#define CONTROLLER_MAX_OBJ 512

struct Appstate;

/* Functions into ctx that object methods can call back into. */
typedef void(ObjDestroy)(void **);
struct ObjSuperMeth {
	ObjDestroy *destroy_cb;
};

typedef void(ObjTick)(void **, struct Appstate *, struct ObjSuperMeth *ctx);
typedef int(ObjRender)(void **, struct Appstate *);

struct Object {
	void *obj; /* used for some (legal!) punning :) */
	int in_use;
	ObjTick *tick;
	ObjRender *render;
	struct Object *prev;
	struct Object *next;
	struct Controller *ctx; /* the context holding this element */
};

struct Controller {
	size_t n_obj;
	struct Object pool[CONTROLLER_MAX_OBJ];
	struct Object *objs;
	struct Object *prev_slot;
};

void
controller_init(struct Controller *ctx);

int
controller_add(
	struct Controller *ctx,
	void *obj_,
	ObjTick tick,
	ObjRender render
);

void
controller_tick(struct Controller *ctx, struct Appstate *st);

int
controller_render(struct Controller *ctx, struct Appstate *st);

/* Passed to `controller_tick`, to be called to dispose of the object. */
void
object_destroy_cb(void **obj);

#endif
