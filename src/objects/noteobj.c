#include <SDL3/SDL_rect.h>
#include <stdio.h>
#include <stdlib.h>

#include "appstate.h"
#include "objects/chartplayer.h"
#include "objects/judgement.h"
#include "objects/noteobj.h"
#include "util.h"

void
noteobj_from_repr(
	struct NoteObj *dst,
	struct NoteObjRepr *src,
	const struct Config *config
)
{
	bool right = src->quadrant == 1 || src->quadrant == 2;
	bool down = src->quadrant == 2 || src->quadrant == 3;

	int src_x = config->note_spawn.x;
	int src_y = config->note_spawn.y;
	int targ_x = config->judgement_pos[src->targ_lane].x;
	int targ_y = config->judgement_pos[src->targ_lane].y;

	int dist_x = 0;
	if (src->n_bounces == 0) {
		dist_x = abs(targ_x - src_x);
	} else {
		bool n_bounces_odd = src->n_bounces % 2;
		/* Distance to first bounce off the wall + last bounce to target. */
		if (right)
			dist_x = (config->game_area_w - src_x) +
				(n_bounces_odd ? config->game_area_w - targ_x : targ_x) -
				(2 * config->noteobj_radius);
		else
			dist_x = src_x + /**/
				(n_bounces_odd ? targ_x : config->game_area_w - targ_x) -
				(2 * config->noteobj_radius);
		/* Then the rest of the bounces. */
		if (src->n_bounces > 1)
			dist_x += (src->n_bounces - 1) *
				(config->game_area_w - 2 * config->noteobj_radius);
	}

	int dist_y = 0;
	if (down)
		dist_y = targ_y - src_y;
	else
		dist_y = targ_y + src_y - 2 * config->noteobj_radius;

	double spd_x = 1000.0 * dist_x / (config->noteobj_ttl * config->target_fps);
	double spd_y = 1000.0 * dist_y / (config->noteobj_ttl * config->target_fps);

	dst->type = src->type;
	dst->pos_x = config->note_spawn.x;
	dst->pos_y = config->note_spawn.y;
	dst->vel_x = (right ? 1 : -1) * spd_x;
	dst->vel_y = (down ? 1 : -1) * spd_y;
	dst->targ_lane = src->targ_lane;
	dst->targ_time = src->targ_time;
	dst->hit_delta = 1ULL << 63;
	dst->hit = false;
	dst->missed = false;
}

/* Implementing Object. */

void
noteobj_handle_event(void **note_, SDL_Event *ev)
{
	/* Keypresses are handled here. See [Judgement keypress handling] */
	struct NoteObj *note = *note_;
	if (note->hit || note->hit_delta > JUDGEMENT_BUFFER_BAD)
		return;

	int lane = -1;
	if (ev->type == SDL_EVENT_KEY_DOWN || ev->type == SDL_EVENT_KEY_UP) {
		if (ev->key.repeat)
			return;
		switch (ev->key.key) {
		case SDLK_A:
			lane = 0;
			break;
		case SDLK_S:
			lane = 1;
			break;
		case SDLK_D:
			lane = 2;
			break;
		case SDLK_F:
			lane = 3;
			break;
		case SDLK_J:
			lane = 4;
			break;
		case SDLK_K:
			lane = 5;
			break;
		case SDLK_L:
			lane = 6;
			break;
		case SDLK_SEMICOLON:
			lane = 7;
			break;
		}
	}

	if (lane != note->targ_lane)
		return;

	if (ev->type == SDL_EVENT_KEY_DOWN) {
		object_emit_signal(note_, "note:hit", NULL);
	} else if (ev->type == SDL_EVENT_KEY_UP) {
		object_emit_signal(note_, "note:rel", NULL);
	}
}

void
noteobj_tick(void **note_)
{
	struct NoteObj *note = *note_;
	struct Appstate *st = ctrl_get_appstate(note_);

	struct ChartPlayer *player =
		ctrl_get_parent(note_) ? *ctrl_get_parent(note_) : NULL;
	uint64_t start_tick = player ? player->start_tick : 0;
	uint64_t time =
		ticks_to_ms(st->tick - start_tick + 1, st->config.target_fps);
	note->hit_delta = DIFF(time, note->targ_time);

	if (note->hit)
		ctrl_destroy_object(note_);

	if (note->pos_x <= st->config.noteobj_radius ||
	    note->pos_x >= st->config.game_area_w - st->config.noteobj_radius)
		note->vel_x = -note->vel_x;
	if (note->pos_y <= st->config.noteobj_radius)
		note->vel_y = -note->vel_y;
	note->pos_x += note->vel_x;
	note->pos_y += note->vel_y;

	if (note->hit_delta > JUDGEMENT_BUFFER_BAD && time > note->targ_time)
		note->missed = true;
	return;
}

int
noteobj_render(void **note_)
{
	struct NoteObj *note = *note_;
	struct Appstate *st = ctrl_get_appstate(note_);

	SDL_FRect rect = {
		.x = note->pos_x - st->config.noteobj_radius,
		.y = note->pos_y - st->config.noteobj_radius,
		.w = 2 * st->config.noteobj_radius,
		.h = 2 * st->config.noteobj_radius
	};
	SDL_Texture *sprite;
	switch (note->type) {
	case NOTEOBJ_PRIMARY:
		sprite = !note->missed ? st->sprites.obj_primary
							   : st->sprites.obj_primary_miss;
		break;
	case NOTEOBJ_SECONDARY:
		sprite = !note->missed ? st->sprites.obj_secondary
							   : st->sprites.obj_secondary_miss;
		break;
	}
	SDL_RenderTexture(st->sdl_renderer, sprite, NULL, &rect);

	return 0;
}
