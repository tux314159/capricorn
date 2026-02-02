#include <SDL3/SDL_rect.h>
#include <assert.h>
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
	if (src->type == NOTEOBJ_TAP) {
		bool right = src->quadrant == 1 || src->quadrant == 2;
		bool down = src->quadrant == 2 || src->quadrant == 3;

		int src_x = config->note_tap_spawn.x;
		int src_y = config->note_tap_spawn.y;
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

		double spd_x =
			1000.0 * dist_x / (config->noteobj_ttl * config->target_fps);
		double spd_y =
			1000.0 * dist_y / (config->noteobj_ttl * config->target_fps);
		dst->pos_x = config->note_tap_spawn.x;
		dst->pos_y = config->note_tap_spawn.y;
		dst->vel_x = (right ? 1 : -1) * spd_x;
		dst->vel_y = (down ? 1 : -1) * spd_y;
	} else if (src->type == NOTEOBJ_HOLD) {
		SDL_Point targ = config->judgement_pos[src->targ_lane];
		dst->pos_x = targ.x;
		dst->pos_y = -config->noteobj_radius;
		dst->vel_x = 0;
		dst->vel_y = 1000.0 * (targ.y + config->noteobj_radius) /
			(config->noteobj_ttl * config->target_fps);
	} else {
		assert(false);
	}

	dst->type = src->type;
	dst->duration = src->duration;
	dst->targ_time = src->targ_time;
	dst->lane = src->targ_lane;
	dst->hit_delta = 1 << 30;
	dst->hit = false;
	dst->hold_done = false;
	dst->missed = false;
}

bool
noteobj_still_visible(struct NoteObj *note, struct Config *config)
{
	int edge = config->game_area_h + config->noteobj_radius;
	if (note->type == NOTEOBJ_TAP)
		return note->pos_y < edge;
	else if (note->type == NOTEOBJ_HOLD)
		return note->pos_y -
			note->vel_y * ms_to_ticks(note->duration, config->target_fps) <
			edge;
	else
		assert(false);
}

/* Implementing Object. */

void
noteobj_handle_event(void **note_, SDL_Event *ev)
{
	/* Keypresses are handled here. See [Judgement keypress handling] */
	struct NoteObj *note = *note_;
	if (note->missed)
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

	if (lane != note->lane)
		return;

	if (ev->type == SDL_EVENT_KEY_DOWN && !note->hit)
		object_emit_signal(note_, "note:hit", NULL);
	else if (note->type == NOTEOBJ_HOLD && ev->type == SDL_EVENT_KEY_UP &&
	         note->hit)
		object_emit_signal(note_, "note:rel", NULL);
}

void
noteobj_tick(void **note_)
{
	struct NoteObj *note = *note_;
	struct Appstate *st = ctrl_get_appstate(note_);

	struct ChartPlayer *player =
		ctrl_get_parent(note_) ? *ctrl_get_parent(note_) : NULL;
	int start_tick = player ? player->start_tick : 0;
	int time = ticks_to_ms(st->tick - start_tick + 1, st->config.target_fps);
	note->hit_delta = abs(time - note->targ_time);

	if (!noteobj_still_visible(note, &st->config))
		ctrl_destroy_object(note_);

	if ((note->type == NOTEOBJ_TAP && note->hit) ||
	    (note->type == NOTEOBJ_HOLD && note->hold_done))
		ctrl_destroy_object(note_);

	if (note->type == NOTEOBJ_TAP) {
		if (note->pos_x <= st->config.noteobj_radius ||
		    note->pos_x >= st->config.game_area_w - st->config.noteobj_radius)
			note->vel_x = -note->vel_x;
		if (note->pos_y <= st->config.noteobj_radius)
			note->vel_y = -note->vel_y;
	}
	note->pos_x += note->vel_x;
	note->pos_y += note->vel_y;

	if (!note->hit && note->hit_delta > JUDGEMENT_BUFFER_BAD &&
	    time > note->targ_time)
		note->missed = true;
	return;
}

int
noteobj_render(void **note_)
{
	struct NoteObj *note = *note_;
	struct Appstate *st = ctrl_get_appstate(note_);

	SDL_FRect note_pos = {
		.x = note->pos_x - st->config.noteobj_radius,
		.y = note->pos_y - st->config.noteobj_radius,
		.w = 2 * st->config.noteobj_radius,
		.h = 2 * st->config.noteobj_radius
	};
	SDL_FRect note_end_pos = {
		.x = note->pos_x - st->config.noteobj_radius,
		.y = note->pos_y - st->config.noteobj_radius -
			note->vel_y * ms_to_ticks(note->duration, st->config.target_fps),
		.w = 2 * st->config.noteobj_radius,
		.h = 2 * st->config.noteobj_radius
	};
	SDL_Texture *sprite;
	if (note->type == NOTEOBJ_TAP) {
		sprite = !note->missed ? st->sprites.obj_tap : st->sprites.obj_tap_miss;
		SDL_RenderTexture(st->sdl_renderer, sprite, NULL, &note_pos);
	} else {
		sprite =
			!note->missed ? st->sprites.obj_hold : st->sprites.obj_hold_miss;
		/* Make note head stop there while being held. */
		if (note->hit)
			note_pos.y = st->config.judgement_pos[note->lane].y -
				st->config.noteobj_radius;
		SDL_RenderTexture(st->sdl_renderer, sprite, NULL, &note_pos);
		SDL_RenderTexture(st->sdl_renderer, sprite, NULL, &note_end_pos);
	}

	return 0;
}
