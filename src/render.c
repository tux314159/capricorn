#include <stdio.h>
#include <string.h>

#include "render.h"

int
renderctx_add(
	struct RenderCtx *rr,
	enum RenderObjType type,
	void *obj,
	ROTick *tick,
	RORender *render
)
{
	struct RenderObj *robj = rr->prev_slot;
	while (robj->type != RENDEROBJ_NOTHING) {
		robj++;
		if (robj == rr->pool + RENDER_MAX_OBJ)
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
renderctx_init(struct RenderCtx *rr)
{
	rr->n_obj = 0;
	memset(rr->pool, 0, sizeof(rr->pool));
	rr->objs = NULL;
	rr->prev_slot = rr->pool;
}

void
renderctx_tick(struct RenderCtx *rr, struct Appstate *st)
{
	for (struct RenderObj *obj = rr->objs; obj; obj = obj->next)
		obj->tick(&obj->obj, st, renderctx_destroy_cb);
}

int
renderctx_render(struct RenderCtx *rr, struct Appstate *st)
{
	for (struct RenderObj *obj = rr->objs; obj; obj = obj->next) {
		int res = obj->render(&obj->obj, st);
		if (res)
			return res;
	}
	return 0;
}

void
renderctx_destroy_cb(void **obj_)
{
	struct RenderObj *obj = (struct RenderObj *)obj_;
	obj->type = RENDEROBJ_NOTHING;
	obj->ctx->objs = obj->next;
}
