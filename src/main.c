#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <stdio.h>
#include <stdlib.h>

#include "appstate.h"
#include "event_handler.h"
#include "game_constants.h"
#include "noteobj.h"

int
update(struct Appstate *st);

int
ensure_framerate(struct Appstate *st);

int
main(int argc, char *argv[])
{
	struct Appstate appstate;
	SDL_Window *window = NULL;
	SDL_Renderer *renderer = NULL;

	SDL_SetAppMetadata("Rhythm game", "v0.0.1", "");

	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
		SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!MIX_Init()) {
		SDL_Log("Couldn't initialise SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!SDL_CreateWindowAndRenderer(
			"game",
			640,
			640,
			SDL_WINDOW_RESIZABLE,
			&window,
			&renderer
		)) {
		SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}
	SDL_SetRenderLogicalPresentation(
		renderer,
		640,
		640,
		SDL_LOGICAL_PRESENTATION_LETTERBOX
	);

	/* Set up appstate */
	appstate_init(&appstate);
	appstate.window = window;
	appstate.renderer = renderer;
	appstate.sprites.obj_primary =
		IMG_LoadTexture(renderer, "assets/obj_hit.png");
	appstate.sprites.obj_secondary =
		IMG_LoadTexture(renderer, "assets/obj_hit2.png");

	struct NoteObjRepr note = {
		.type = NOTEOBJ_PRIMARY,
		.quadrant = 1,
		.n_bounces = 1,
		.targ_time = 0,
		.targ_lane = 2
	};

	struct NoteObjCalc out;
	noteobj_prepare(&note, &out);
	appstate.note = out;
	appstate.x = 320;
	appstate.y = 120;

	int result = 0;
	while (!result) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			result = handleEvent(&appstate, &event);

			if (result != SDL_APP_CONTINUE)
				goto terminate;
		}

		SDL_Delay(26); /* artificial delay */
		do {
			result = update(&appstate);
		} while (ensure_framerate(&appstate));
	}

terminate:
	SDL_Quit();
	MIX_Quit();

	return 0;
}

int
ensure_framerate(struct Appstate *st)
{
	int deltat = SDL_GetTicksNS() - st->_p.last_tick_time;
	double nspf = 1000000000.0 / GAME_TARGET_FPS;
	st->tick++;

	if (st->_p.total_delay > nspf) {
		st->_p.total_delay -= nspf;
		puts("frame skipped");
		return 1; /* skip this frame */
	}

	if (deltat < nspf)
		SDL_DelayPrecise(nspf - deltat);
	else
		st->_p.total_delay += deltat - nspf;

	st->_p.last_tick_time = SDL_GetTicksNS();
	return 0;
}

void
draw_at(struct Appstate *st, double x, double y)
{
	SDL_FRect rect = {
		.x = x - NOTEOBJ_RADIUS,
		.y = y - NOTEOBJ_RADIUS,
		.w = 2 * NOTEOBJ_RADIUS,
		.h = 2 * NOTEOBJ_RADIUS
	};
	SDL_RenderTexture(st->renderer, st->sprites.obj_primary, NULL, &rect);
}

int
update(struct Appstate *st)
{
	SDL_SetRenderDrawColor(st->renderer, 69, 42, 128, 255);
	SDL_RenderClear(st->renderer);

	const SDL_Point judgement_pos[] = {
		{120, 580},
		{200, 580},
		{280, 580},
		{360, 580},
		{440, 580},
		{520, 580},
		{40, 500},
		{600, 500},
	};
	for (int i = 0; i < 8; i++) {
		draw_at(st, judgement_pos[i].x, judgement_pos[i].y);
	}

	/* TODO: judgement areas, 6+2 */
	draw_at(st, st->x, st->y);
	if (st->x <= 15 || st->x >= GAME_AREA_W - 15)
		st->note.vel_x = -st->note.vel_x;
	if (st->y <= 15)
		st->note.vel_y = -st->note.vel_y;
	st->x += st->note.vel_x;
	st->y += st->note.vel_y;
	SDL_RenderPresent(st->renderer);

	return 0;
}
