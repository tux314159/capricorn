#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <stdio.h>

#include "appstate.h"
#include "event_handler.h"
#include "objects/noteobj.h"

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

	SDL_SetAppMetadata(PROJECT_NAME, PROJECT_VERSION, "");

	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
		SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	if (!MIX_Init()) {
		SDL_Log("Couldn't initialise SDL: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	SDL_DisplayID dispId = 0;
	{
		SDL_DisplayID *displays = NULL;
		int count;
		displays = SDL_GetDisplays(&count);
		if (count == 1) {
			dispId = *displays;
		} else if (count == 0) {
			SDL_Log(
				"No display connected.\n"
				"We highly recommend having a display so you can see the notes."
			);
			return SDL_APP_FAILURE;
		} else {
			// TODO: This
			SDL_Log(
				"Number of displays: %d;\n"
				"Multi-display handling has not been implemented.",
				count
			);
			return SDL_APP_FAILURE;
		}
	}

	appstate.display_mode = NULL;
	appstate.display_mode = SDL_GetDesktopDisplayMode(dispId);
	if (appstate.display_mode == NULL) {
		SDL_Log("Unable to get display mode: %s", SDL_GetError());
	}

	appstate.window_size = (SDL_FRect){.x = 0,
	                                   .y = 0,
	                                   .w = appstate.display_mode->w / 2,
	                                   .h = appstate.display_mode->h / 2};

	if (!SDL_CreateWindowAndRenderer(
			PROJECT_NAME,
			appstate.window_size.w,
			appstate.window_size.h,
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
	appstate._p.last_tick_time = SDL_GetTicksNS();
	appstate._p.total_delay = 0;
	appstate.config = (struct Config){.game_area_h = 640,
	                                  .game_area_w = 640,
	                                  .target_fps = 60,
	                                  .noteobj_radius = 15,
	                                  .noteobj_ttl = 2800,
	                                  .judgement_pos =
	                                      {
											  {120, 580},
											  {200, 580},
											  {280, 580},
											  {360, 580},
											  {440, 580},
											  {520, 580},
											  {40, 500},
											  {600, 500},
										  },
	                                  .note_spawn = {320, 120}};
	appstate.tick = 0;
	appstate.sdl_window = window;
	appstate.sdl_renderer = renderer;
	controller_init(&appstate.render_ctx);
	appstate.sprites.obj_primary =
		IMG_LoadTexture(renderer, "assets/obj_hit.png");
	if (appstate.sprites.obj_primary == NULL) {
		SDL_Log(
			"Unable to load texture: obj_primary;\n"
			"%s",
			SDL_GetError()
		);
	}

	appstate.sprites.obj_secondary =
		IMG_LoadTexture(renderer, "assets/obj_hit2.png");
	if (appstate.sprites.obj_secondary == NULL) {
		SDL_Log(
			"Unable to load texture: obj_secondary;\n"
			"%s",
			SDL_GetError()
		);
	}

	struct NoteObjRepr note = {
		.type = NOTEOBJ_PRIMARY,
		.quadrant = 1,
		.n_bounces = 1,
		.targ_time = 0,
		.targ_lane = 2
	};

	struct NoteObj *out = noteobj_prepare(&note, &appstate.config);
	controller_add(
		&appstate.render_ctx,
		COBJ_NOTE,
		out,
		&noteobj_tick,
		&noteobj_render
	);

	int result = 0;
	while (!result) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			result = handleEvent(&appstate, &event);

			if (result != SDL_APP_CONTINUE)
				goto terminate;
		}

		// SDL_Delay(26); /* artificial delay */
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
	double nspf = 1000000000.0 / st->config.target_fps;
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
draw_at(struct Appstate *st, double x, double y, double scale_factor)
{
	SDL_FRect rect = {.x = x - 15, .y = y - 15, .w = 2 * 15, .h = 2 * 15};
	SDL_RenderTexture(st->sdl_renderer, st->sprites.obj_secondary, NULL, &rect);
}

int
update(struct Appstate *st)
{
	const double scale_factor = st->window_size.h / 640;

	SDL_SetRenderDrawColor(st->sdl_renderer, 69, 42, 128, 255);

	const SDL_FRect playfield = {.h = 640, .w = 640, .x = 0, .y = 0};

	SDL_RenderFillRect(st->sdl_renderer, &playfield);

	// X value of draw_at is already corrected by
	// SDL_LOGICAL_PRESENTATION_LETTERBOX
	for (int i = 0; i < 8; i++) {
		draw_at(
			st,
			st->config.judgement_pos[i].x,
			st->config.judgement_pos[i].y,
			scale_factor
		);
	}
	controller_tick(&st->render_ctx, st);
	controller_render(&st->render_ctx, st);
	SDL_RenderPresent(st->sdl_renderer);

	return 0;
}
