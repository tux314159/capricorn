#ifndef INCLUDE_RENDER_H
#define INCLUDE_RENDER_H

#include "SDL3/SDL_rect.h"

#define RENDER_MAX_OBJ 1024

enum RenderObjType {
	RENDEROBJ_NOTE_PRIMARY,
	RENDEROBJ_NOTE_SECONDARY,
};

struct RenderObj {
	enum RenderObjType type;
	SDL_Point pos;
};

struct RenderCtx {
	size_t n_obj;
	struct RenderObj buf[RENDER_MAX_OBJ];
};

#endif
