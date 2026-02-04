#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <stdio.h>

#include "appstate.h"
#include "objects/chartplayer.h"
#include "objects/judgement.h"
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
	appstate.sdl_mixer =
		MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);

	appstate.window_size = (SDL_FRect){.x = 0, .y = 0, .w = 640, .h = 640};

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
											  {40, 500},
											  {120, 580},
											  {200, 580},
											  {280, 580},
											  {360, 580},
											  {440, 580},
											  {520, 580},
											  {600, 500},
										  },
	                                  .note_tap_spawn = {320, 120}};
	appstate.tick = 0;
	appstate.sdl_window = window;
	appstate.sdl_renderer = renderer;
	controller_init(&appstate.controller, &appstate);
	appstate.sprites = (struct AllSprites){
		.obj_tap = IMG_LoadTexture(renderer, "assets/hit_object.png"),
		.obj_hold = IMG_LoadTexture(renderer, "assets/receiver.png"),
		.obj_tap_miss = IMG_LoadTexture(renderer, "assets/hit_object.png"),
		.obj_hold_miss = IMG_LoadTexture(renderer, "assets/receiver.png"),
	};
	SDL_SetTextureAlphaMod(appstate.sprites.obj_tap_miss, 100);
	SDL_SetTextureAlphaMod(appstate.sprites.obj_hold_miss, 100);
	struct Judgement judge;
	for (int i = 0; i < 8; i++)
		judge.oldest[i] = NULL;

	struct Chart chart;
	struct ChartPlayer player;
	FILE *chartfile =
		fopen("assets/charts/monkeys_spinning_monkeys/chart", "r");
	char *chart_raw;
	fscanf(chartfile, "%m[^\001]", &chart_raw);
	parse_chart(&chart, chart_raw);
	player.chart = &chart;
	player.next_note = 0;
	player.start_tick = 0;
	struct Object *player_obj = controller_add(
		&appstate.controller,
		NULL,
		&player,
		(struct ObjVtable){.tick = chartplayer_tick}
	);
	player.judge = controller_add(
		&appstate.controller,
		&player_obj->obj,
		&judge,
		(struct ObjVtable){.tick = judgement_tick, .render = judgement_render}
	);
	MIX_Audio *audio = MIX_LoadAudio(
		appstate.sdl_mixer,
		"assets/monkeys_spinning_monkeys.mp3",
		true
	);
	MIX_PlayAudio(appstate.sdl_mixer, audio);

	/* Main loop. */
	int result = 0;
	while (!result) {
		SDL_Event ev;
		while (SDL_PollEvent(&ev)) {
			if (ev.type == SDL_EVENT_QUIT)
				goto terminate;
			controller_handle_event(&appstate.controller, &ev);
		}

		do {
			const SDL_FRect playfield = {.h = 640, .w = 640, .x = 0, .y = 0};
			controller_tick(&appstate.controller);
			SDL_SetRenderDrawColor(appstate.sdl_renderer, 8, 12, 30, 255);
			SDL_RenderFillRect(appstate.sdl_renderer, &playfield);
			controller_render(&appstate.controller);
			SDL_RenderPresent(appstate.sdl_renderer);

		} while (ensure_framerate(&appstate));
	}

terminate:
	MIX_Quit();
	SDL_Quit();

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
		return 1; /* skip this frame */
	}

	if (deltat < nspf)
		SDL_DelayPrecise(nspf - deltat);
	else
		st->_p.total_delay += deltat - nspf;

	st->_p.last_tick_time = SDL_GetTicksNS();
	return 0;
}
