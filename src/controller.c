#include <assert.h>
#include <string.h>

#include "controller.h"
#include "util.h"

void
controller_init(struct Controller *ctx, void *appstate)
{
	ctx->n_obj = 0;
	memset(ctx->pool, 0, sizeof(ctx->pool));
	ctx->objs = NULL;
	ctx->prev_slot = ctx->pool;
	ctx->appstate = appstate;
	ctx->free_sigs = NULL;
}

struct Object *
controller_add(
	struct Controller *ctx,
	struct Object *parent,
	void *obj,
	struct ObjVtable vtable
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

	robj->obj = obj;
	robj->parent = parent;
	robj->vtable = vtable;
	robj->ctx = ctx;
	for (int i = 0; i < OBJECT_MAX_SIGNAL; i++)
		robj->sig_callbacks[i] = NULL;
	robj->in_use = true;
	return robj;
}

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
			obj->vtable.handle_event(&obj->obj, ev);
}

void
controller_tick(struct Controller *ctx)
{
	for (struct Object *obj = ctx->objs; obj; obj = obj->next)
		if (obj->vtable.tick)
			obj->vtable.tick(&obj->obj);
}

int
controller_render(struct Controller *ctx)
{
	for (struct Object *obj = ctx->objs; obj; obj = obj->next)
		if (obj->vtable.render)
			RET_IF_FAIL(obj->vtable.render(&obj->obj));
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
	struct ObjSignalReg *reg = obj->ctx->free_sigs;
	struct ObjSignalReg **cbs = _find_signal_cbs(emitter, sig_name);
	assert(cbs);
	if (reg)
		obj->ctx->free_sigs = obj->ctx->free_sigs->next_free;
	else
		reg = xmalloc(sizeof(*reg));
	strncpy(reg->sig_name, sig_name, SIGNAL_NAME_MAX);
	reg->obj = obj;
	reg->cb = cb;
	reg->enabled = true;
	reg->prev = NULL;
	reg->next = *cbs;
	if (*cbs)
		(*cbs)->prev = reg;
	*cbs = reg;
	reg->next_by_obj = obj->sig_registered;
	reg->next_free = NULL;
	obj->sig_registered = reg;
}

int
object_emit_signal(void **obj_, char sig_name[], void *data)
{
	struct Object *obj = (struct Object *)obj_;
	struct ObjSignalReg **cbs = _find_signal_cbs(obj, sig_name);
	assert(cbs);
	int resp = 0;
	for (struct ObjSignalReg *cb = *cbs; cb; cb = cb->next)
		if (cb->enabled)
			resp += cb->cb(&cb->obj->obj, obj_, data);
	return resp;
}

void
ctrl_destroy_object(void **obj_)
{
	struct Object *obj = (struct Object *)obj_;
	obj->in_use = false;
	if (obj->next)
		obj->next->prev = obj->prev;
	if (obj->prev)
		obj->prev->next = obj->next;
	else
		obj->ctx->objs = obj->next;
	for (struct ObjSignalReg *p = obj->sig_registered; p; p = p->next_by_obj) {
		if (p->prev) {
			p->prev->next = p->next;
			if (p->next)
				p->next->prev = p->prev;
			p->next_free = obj->ctx->free_sigs;
			obj->ctx->free_sigs = p;
		} else {
			p->enabled = false; /* first one never gets deleted */
			continue;
		}
	}
}

struct Appstate *
ctrl_get_appstate(void **obj_)
{
	struct Object *obj = (struct Object *)obj_;
	return obj->ctx->appstate;
}

void **
ctrl_get_parent(void **obj_)
{
	struct Object *obj = (struct Object *)obj_;
	if (obj->parent)
		return &obj->parent->obj;
	else
		return NULL;
}
