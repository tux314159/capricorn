#ifndef INCLUDE_CONTROLLER_H
#define INCLUDE_CONTROLLER_H

#include <SDL3/SDL_events.h>
#include <stddef.h>
#define CONTROLLER_MAX_OBJ 512
#define OBJECT_MAX_SIGNAL 8 /* probably have to increase this in the future */
#define SIGNAL_NAME_MAX 16

struct ObjVtable {
	void (*handle_event)(void **obj, SDL_Event *ev);
	void (*tick)(void **obj);
	int (*render)(void **obj);
};

typedef bool
ObjSignalCb(void **recver, void **sender, void *data);

struct ObjSignalReg {
	char sig_name[SIGNAL_NAME_MAX];
	struct Object *obj; /* that registered this cb */
	ObjSignalCb *cb;
	struct ObjSignalReg *prev;
	struct ObjSignalReg *next;
	struct ObjSignalReg *next_by_obj;
	struct ObjSignalReg *next_free;
	bool enabled;
};

struct Object {
	void *obj; /* must be first field for some (legal!) punning :) */
	struct Object *parent; /* todo: maybe implement some machinery */
	struct ObjVtable vtable;
	struct Controller *ctx; /* the context holding this element */
	struct ObjSignalReg *sig_callbacks[OBJECT_MAX_SIGNAL];
	struct ObjSignalReg *sig_registered; /* signals I am watching */
	struct Object *prev;
	struct Object *next;
	bool in_use;
};

struct Controller {
	size_t n_obj;
	struct Object pool[CONTROLLER_MAX_OBJ];
	struct Object *objs;
	struct Object *prev_slot;
	struct ObjSignalReg *free_sigs;
	void *appstate; /* only passed opaquely, promise */
};

void
controller_init(struct Controller *ctx, void *appstate);

void
controller_handle_event(struct Controller *ctx, SDL_Event *ev);

struct Object *
controller_add(
	struct Controller *ctx,
	struct Object *parent,
	void *obj,
	struct ObjVtable vtable
);

void
controller_tick(struct Controller *ctx);

int
controller_render(struct Controller *ctx);

void
object_register_signal(
	struct Object *obj,
	struct Object *emitter,
	char sig_name[],
	ObjSignalCb *cb
);

/* Emit a signal to everyone who has previously registered.
 * Returns number of responses.
 */
int
object_emit_signal(void **obj_, char sig_name[], void *data);

void
ctrl_destroy_object(void **obj_);

struct Appstate *
ctrl_get_appstate(void **obj_);

void **
ctrl_get_parent(void **obj_);

#endif
