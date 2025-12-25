#include "objects/judgement.h"
#include "appstate.h"
#include <stdio.h>

void
judgement_handle_event(
	void **judgement,
	struct ObjSuperMeth *ctx,
	SDL_Event *ev
)
{
	if (ev->type == SDL_EVENT_KEY_DOWN) {
		if (ev->key.repeat)
			return;
		if (ev->key.key == SDLK_F) {
			char k = 'F';
			object_emit_signal(judgement, "hit", &k);
		}
	} else if (ev->type == SDL_EVENT_KEY_UP) {
		if (ev->key.key == SDLK_F)
			puts("F up");
	}
}

void
judgement_tick(void **judgement, struct ObjSuperMeth *ctx)
{
	return;
}

int
judgement_render(void **judgement, struct ObjSuperMeth *ctx)
{
	struct Appstate *st = ctx->get_appstate(judgement);
	for (int i = 0; i < 8; i++) {
		SDL_FRect rect = {
			.x = st->config.judgement_pos[i].x - st->config.noteobj_radius,
			.y = st->config.judgement_pos[i].y - st->config.noteobj_radius,
			.w = 2 * 15,
			.h = 2 * 15
		};
		SDL_RenderTexture(
			st->sdl_renderer,
			st->sprites.obj_secondary,
			NULL,
			&rect
		);
	}
	return 0;
}
