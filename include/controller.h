#ifndef INCLUDE_CONTROLLER_H
#define INCLUDE_CONTROLLER_H

#include <stddef.h>
#define CONTROLLER_MAX_OBJ 512

enum ObjectType {
	COBJ_NOTHING = 0,
	COBJ_NOTE,
};

struct Appstate;
typedef void(ObjDestroy)(void **);
typedef void(ObjTick)(void **, struct Appstate *, ObjDestroy);
typedef int(ObjRender)(void **, struct Appstate *);

struct Object {
	void *obj; /* used for some (legal!) punning :) */
	enum ObjectType type;
	ObjTick *tick;
	ObjRender *render;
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
controller_init(struct Controller *rr);

void
controller_tick(struct Controller *rr, struct Appstate *st);

int
controller_render(struct Controller *rr, struct Appstate *st);

int
controller_add(
	struct Controller *rr,
	enum ObjectType type,
	void *obj_,
	ObjTick tick,
	ObjRender render
);

/* Passed to `controller_tick`, to be called to dispose of the object. */
void
object_destroy_cb(void **obj);

#endif
