#include "objects/judgement.h"
#include "appstate.h"

void
judgement_handle_event(void **judgement, SDL_Event *ev)
{
	struct Appstate *st = ctrl_get_appstate(judgement);
	struct JudgeHitEv hit = {.tick = st->tick};
	if (ev->type == SDL_EVENT_KEY_DOWN) {
		if (ev->key.repeat)
			return;
		switch (ev->key.key) {
		case SDLK_F:
			hit.lane = 2;
			break;
		case SDLK_G:
			hit.lane = 3;
			break;
		default:
			goto no_emit;
		}
		object_emit_signal(judgement, "hit", &hit);
	no_emit:;
	} else if (ev->type == SDL_EVENT_KEY_UP) {
	}
}

void
judgement_tick(void **judgement)
{
	return;
}

int
judgement_render(void **judgement)
{
	struct Appstate *st = ctrl_get_appstate(judgement);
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
