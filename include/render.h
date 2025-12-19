#ifndef INCLUDE_RENDER_H
#define INCLUDE_RENDER_H

#include <stddef.h>
#define RENDER_MAX_OBJ 512

enum RenderObjType {
	RENDEROBJ_NOTHING = 0,
	RENDEROBJ_NOTE,
};

struct Appstate;
typedef void(RODestroy)(void **);
typedef void(ROTick)(void **, struct Appstate *, RODestroy);
typedef int(RORender)(void **, struct Appstate *);

struct RenderObj {
	void *obj; /* used for some (legal!) punning :) */
	enum RenderObjType type;
	ROTick *tick;
	RORender *render;
	struct RenderObj *next;
	struct RenderCtx *ctx; /* the context holding this element */
};

struct RenderCtx {
	size_t n_obj;
	struct RenderObj pool[RENDER_MAX_OBJ];
	struct RenderObj *objs;
	struct RenderObj *prev_slot;
};

void
renderctx_init(struct RenderCtx *rr);

void
renderctx_tick(struct RenderCtx *rr, struct Appstate *st);

int
renderctx_render(struct RenderCtx *rr, struct Appstate *st);

int
renderctx_add(
	struct RenderCtx *rr,
	enum RenderObjType type,
	void *obj_,
	ROTick tick,
	RORender render
);

/* Passed to `renderctx_tick`, to be called to dispose of the object. */
void
renderctx_destroy_cb(void **obj);

#endif
