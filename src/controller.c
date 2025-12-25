#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "controller.h"

void
controller_init(struct Controller *ctx, void *appstate)
{
	ctx->n_obj = 0;
	memset(ctx->pool, 0, sizeof(ctx->pool));
	ctx->objs = NULL;
	ctx->prev_slot = ctx->pool;
	ctx->appstate = appstate;
}

struct Object *
controller_add(struct Controller *ctx, void *obj, struct ObjVtable vtable)
{
	struct Object *robj = ctx->prev_slot;
	while (robj->in_use) {
		robj++;
		if (robj == ctx->pool + CONTROLLER_MAX_OBJ)
			robj = ctx->pool;
	}
	ctx->prev_slot = robj;

	robj->next = ctx->objs;
	robj->prev = NULL;
	if (robj->next)
		robj->next->prev = robj;
	ctx->objs = robj;

	robj->obj = obj;
	robj->vtable = vtable;
	robj->ctx = ctx;
	for (int i = 0; i < OBJECT_MAX_SIGNAL; i++)
		robj->sig_callbacks[i] = NULL;
	robj->in_use = 1;
	return robj;
}

static struct ObjSuperMeth ctxm;

#define RET_IF_FAIL(e)               \
	do {                             \
		int RET_IF_FAIL__res = e;    \
		if (RET_IF_FAIL__res)        \
			return RET_IF_FAIL__res; \
	} while (0);

void
controller_handle_event(struct Controller *ctx, SDL_Event *ev)
{
	for (struct Object *obj = ctx->objs; obj; obj = obj->next)
		if (obj->vtable.handle_event)
			obj->vtable.handle_event(&obj->obj, &ctxm, ev);
}

void
controller_tick(struct Controller *ctx)
{
	for (struct Object *obj = ctx->objs; obj; obj = obj->next)
		if (obj->vtable.tick)
			obj->vtable.tick(&obj->obj, &ctxm);
}

int
controller_render(struct Controller *ctx)
{
	for (struct Object *obj = ctx->objs; obj; obj = obj->next)
		if (obj->vtable.render)
			RET_IF_FAIL(obj->vtable.render(&obj->obj, &ctxm));
	return 0;
}

struct ObjSignalReg **
_find_signal_cbs(struct Object *obj, char sig_name[SIGNAL_NAME_MAX])
{
	struct ObjSignalReg **targ = NULL;
	for (int i = 0; i < OBJECT_MAX_SIGNAL; i++) {
		if (obj->sig_callbacks[i] &&
		    strncmp(obj->sig_callbacks[i]->sig_name, sig_name, 8))
			continue;
		targ = obj->sig_callbacks + i;
	}
	return targ;
}

void
object_register_signal(
	struct Object *obj,
	struct Object *emitter,
	char sig_name[],
	ObjSignalCb *cb
)
{
	struct ObjSignalReg *reg = malloc(sizeof(*reg));
	struct ObjSignalReg **cbs = _find_signal_cbs(emitter, sig_name);
	assert(cbs);
	strncpy(reg->sig_name, sig_name, SIGNAL_NAME_MAX);
	reg->obj = obj;
	reg->cb = cb;
	reg->enabled = 1;
	reg->next = *cbs;
	*cbs = reg;
}

void
object_emit_signal(void **obj_, char sig_name[], void *data)
{
	struct Object *obj = (struct Object *)obj_;
	struct ObjSignalReg **cbs = _find_signal_cbs(obj, sig_name);
	assert(cbs);
	for (struct ObjSignalReg *cb = *cbs; cb; cb = cb->next)
		if (cb->enabled) {
			cb->cb(&cb->obj->obj, data);
		}
}

/* All the callbacks back into controller. */

void
object_destroy_cb(void **obj_)
{
	struct Object *obj = (struct Object *)obj_;
	obj->in_use = 0;
	if (obj->next)
		obj->next->prev = obj->prev;
	if (obj->prev)
		obj->prev->next = obj->next;
	else
		obj->ctx->objs = obj->next;
}

struct Appstate *
object_get_appstate_cb(void **obj_)
{
	struct Object *obj = (struct Object *)obj_;
	return obj->ctx->appstate;
}

/* Global table! */
static struct ObjSuperMeth ctxm = {
	.destroy = object_destroy_cb,
	.get_appstate = object_get_appstate_cb,
};
