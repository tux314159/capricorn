#ifndef INCLUDE_CONTROLLER_H
#define INCLUDE_CONTROLLER_H

#include <SDL3/SDL_events.h>
#include <stddef.h>
#define CONTROLLER_MAX_OBJ 512

/* Functions into ctx that object methods can call back into. */
struct ObjSuperMeth {
	void (*destroy)(void **);
	struct Appstate *(*get_appstate)(void **);
};
struct ObjVtable {
	void (*handle_event)(void **, struct ObjSuperMeth *, SDL_Event *);
	void (*tick)(void **, struct ObjSuperMeth *);
	int (*render)(void **, struct ObjSuperMeth *);
};

struct Object {
	void *obj; /* must be first field for some (legal!) punning :) */
	int in_use;
	struct ObjVtable vtable;
	struct Object *prev;
	struct Object *next;
	struct Controller *ctx; /* the context holding this element */
};

struct Controller {
	size_t n_obj;
	struct Object pool[CONTROLLER_MAX_OBJ];
	struct Object *objs;
	struct Object *prev_slot;
	void *appstate; /* only passed opaquely, promise */
};

void
controller_init(struct Controller *ctx, void *appstate);

void
controller_handle_event(struct Controller *ctx, SDL_Event *ev);

int
controller_add(struct Controller *ctx, void *obj, struct ObjVtable vtable);

void
controller_tick(struct Controller *ctx);

int
controller_render(struct Controller *ctx);

/*
 * Callbacks from objects back into the controller. Passed along
 * inside a static `ObjectSuperMeth` to `tick()` etc.
 */

/* To be called to dispose of the object. */
void
object_destroy_cb(void **obj);

struct Appstate *
object_get_appstate_cb(void **obj);

#endif
