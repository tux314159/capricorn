#ifndef INCLUDE_JUDGEMENT_H
#define INCLUDE_JUDGEMENT_H

#include "controller.h"

void
judgement_handle_event(
	void **judgement,
	struct ObjSuperMeth *ctx,
	SDL_Event *ev
);

void
judgement_tick(void **judgement, struct ObjSuperMeth *ctx);

int
judgement_render(void **judgement, struct ObjSuperMeth *ctx);

#endif
