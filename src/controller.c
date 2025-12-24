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

int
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
	robj->in_use = 1;
	robj->obj = obj;
	robj->vtable = vtable;
	robj->ctx = ctx;

	return 0;
}

/* Global table! */
static struct ObjSuperMeth ctxm = {
	.destroy = object_destroy_cb,
	.get_appstate = object_get_appstate_cb,
};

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
