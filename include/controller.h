#ifndef INCLUDE_CONTROLLER_H
#define INCLUDE_CONTROLLER_H

#include <SDL3/SDL_events.h>
#include <stddef.h>
#define CONTROLLER_MAX_OBJ 512
#define OBJECT_MAX_SIGNAL 8 /* probably have to increase this in the future */
#define SIGNAL_NAME_MAX 8

/* Functions into ctx that object methods can call back into. */
struct ObjSuperMeth {
	void (*destroy)(void **obj);
	struct Appstate *(*get_appstate)(void **obj);
};

struct ObjVtable {
	void (*handle_event)(void **obj, struct ObjSuperMeth *ctx, SDL_Event *ev);
	void (*tick)(void **obj, struct ObjSuperMeth *ctx);
	int (*render)(void **obj, struct ObjSuperMeth *ctx);
};

typedef void
ObjSignalCb(void **obj, void *data);

struct ObjSignalReg {
	char sig_name[SIGNAL_NAME_MAX];
	struct Object *obj; /* that registered this cb */
	ObjSignalCb *cb;
	struct ObjSignalReg *next;
	int enabled;
};

struct Object {
	void *obj; /* must be first field for some (legal!) punning :) */
	struct ObjVtable vtable;
	struct Controller *ctx; /* the context holding this element */
	struct ObjSignalReg *sig_callbacks[OBJECT_MAX_SIGNAL];
	struct Object *prev;
	struct Object *next;
	int in_use;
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

struct Object *
controller_add(struct Controller *ctx, void *obj, struct ObjVtable vtable);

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

void
object_emit_signal(void **obj_, char sig_name[], void *data);

#endif
