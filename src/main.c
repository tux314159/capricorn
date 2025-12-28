#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <stdio.h>

#include "appstate.h"
#include "objects/judgement.h"
#include "objects/noteobj.h"
#include "parser.h"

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
	                                  .target_fps = 144,
	                                  .noteobj_radius = 15,
	                                  .noteobj_ttl = 2200,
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
	controller_init(&appstate.controller, &appstate);
	appstate.sprites.obj_primary =
		IMG_LoadTexture(renderer, "assets/hit_object.png");
	if (appstate.sprites.obj_primary == NULL) {
		SDL_Log(
			"Unable to load texture: obj_primary;\n"
			"%s",
			SDL_GetError()
		);
	}

	appstate.sprites.obj_secondary =
		IMG_LoadTexture(renderer, "assets/receiver.png");
	if (appstate.sprites.obj_secondary == NULL) {
		SDL_Log(
			"Unable to load texture: obj_secondary;\n"
			"%s",
			SDL_GetError()
		);
	}

	/* See comment of parse_line. */
	struct NoteObj *out1 = parse_line("n,2200,1,1,2", appstate.config);
	struct NoteObj *out2 = parse_line("n,2200,1,3,3", appstate.config);
	struct Judgement judge;
	judge.start_tick = 0;
	for (int i = 0; i < 8; i++) {
		judge.nearest[i] = NULL;
		judge.delta[i] = 0;
	}
	struct Object *note1 = controller_add(
		&appstate.controller,
		out1,
		(struct ObjVtable){.handle_event = noteobj_handle_event,
	                       .tick = noteobj_tick,
	                       .render = noteobj_render}
	);
	struct Object *note2 = controller_add(
		&appstate.controller,
		out2,
		(struct ObjVtable){.handle_event = noteobj_handle_event,
	                       .tick = noteobj_tick,
	                       .render = noteobj_render}
	);
	struct Object *judgement = controller_add(
		&appstate.controller,
		&judge,
		(struct ObjVtable){.tick = judgement_tick, .render = judgement_render}
	);
	// object_register_signal(note1, judgement, "hit", judgement_hit_cb);
	// object_register_signal(note2, judgement, "hit", judgement_hit_cb);
	object_register_signal(judgement, note1, "hit", judgement_note_hit_cb);
	object_register_signal(judgement, note2, "hit", judgement_note_hit_cb);

	/* Main loop. */
	int result = 0;
	while (!result) {
		SDL_Event ev;
		while (SDL_PollEvent(&ev)) {
			if (ev.type == SDL_EVENT_QUIT)
				goto terminate;
			controller_handle_event(&appstate.controller, &ev);
		}

		// SDL_Delay(26); /* artificial delay */
		do {
			const SDL_FRect playfield = {.h = 640, .w = 640, .x = 0, .y = 0};
			controller_tick(&appstate.controller);
			SDL_SetRenderDrawColor(appstate.sdl_renderer, 69, 42, 128, 255);
			SDL_RenderFillRect(appstate.sdl_renderer, &playfield);
			controller_render(&appstate.controller);
			SDL_RenderPresent(appstate.sdl_renderer);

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
