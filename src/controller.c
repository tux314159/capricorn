#include <string.h>

#include "controller.h"

void
controller_init(struct Controller *ctx)
{
	ctx->n_obj = 0;
	memset(ctx->pool, 0, sizeof(ctx->pool));
	ctx->objs = NULL;
	ctx->prev_slot = ctx->pool;
}

int
controller_add(
	struct Controller *ctx,
	void *obj,
	ObjTick *tick,
	ObjRender *render
)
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
	robj->tick = tick;
	robj->render = render;
	robj->ctx = ctx;

	return 0;
}

void
controller_tick(struct Controller *ctx, struct Appstate *st)
{
	struct ObjSuperMeth ctxm = {
		.destroy_cb = object_destroy_cb,
	};
	for (struct Object *obj = ctx->objs; obj; obj = obj->next)
		obj->tick(&obj->obj, st, &ctxm);
}

int
controller_render(struct Controller *ctx, struct Appstate *st)
{
	for (struct Object *obj = ctx->objs; obj; obj = obj->next) {
		int res = obj->render(&obj->obj, st);
		if (res)
			return res;
	}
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
