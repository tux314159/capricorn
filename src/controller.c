#include <stdio.h>
#include <string.h>

#include "controller.h"

int
controller_add(
	struct Controller *rr,
	enum ObjectType type,
	void *obj,
	ObjTick *tick,
	ObjRender *render
)
{
	struct Object *robj = rr->prev_slot;
	while (robj->type != COBJ_NOTHING) {
		robj++;
		if (robj == rr->pool + CONTROLLER_MAX_OBJ)
			robj = rr->pool;
	}
	rr->prev_slot = robj;
	robj->next = rr->objs;
	rr->objs = robj;
	robj->type = type;
	robj->obj = obj;
	robj->tick = tick;
	robj->render = render;
	robj->ctx = rr;

	return 0;
}

void
controller_init(struct Controller *rr)
{
	rr->n_obj = 0;
	memset(rr->pool, 0, sizeof(rr->pool));
	rr->objs = NULL;
	rr->prev_slot = rr->pool;
}

void
controller_tick(struct Controller *rr, struct Appstate *st)
{
	for (struct Object *obj = rr->objs; obj; obj = obj->next)
		obj->tick(&obj->obj, st, object_destroy_cb);
}

int
controller_render(struct Controller *rr, struct Appstate *st)
{
	for (struct Object *obj = rr->objs; obj; obj = obj->next) {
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
	obj->type = COBJ_NOTHING;
	obj->ctx->objs = obj->next;
}
