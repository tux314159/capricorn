#include <SDL3/SDL_rect.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "appstate.h"
#include "noteobj.h"

/* First four lanes are primary, last four are secondary  */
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

const SDL_Point primary_source_pos = {320, 120};

void
noteobj_init(struct NoteObjRepr *note)
{
	note->type = NOTEOBJ_PRIMARY;
	note->quadrant = 0;
	note->n_bounces = 0;
	note->targ_time = 0;
	note->targ_lane = 0;
}

void
noteobj_prepare(
	struct NoteObj *out,
	struct NoteObjRepr *from,
	const struct Config *config
)
{
	bool right = from->quadrant == 1 || from->quadrant == 2;
	bool down = from->quadrant == 2 || from->quadrant == 3;

	int src_x = primary_source_pos.x;
	int src_y = primary_source_pos.y;
	int targ_x = judgement_pos[from->targ_lane].x;
	int targ_y = judgement_pos[from->targ_lane].y;

	int dist_x = 0;
	if (from->n_bounces == 0) {
		dist_x = abs(targ_x - src_x);
	} else {
		bool n_bounces_odd = from->n_bounces % 2;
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
		if (from->n_bounces > 1)
			dist_x += (from->n_bounces - 1) *
				(config->game_area_w - 2 * config->noteobj_radius);
	}

	int dist_y = 0;
	if (down)
		dist_y = targ_y - src_y;
	else
		dist_y = targ_y + src_y - 2 * config->noteobj_radius;

	double spd_x = 1000.0 * dist_x / (config->noteobj_ttl * config->target_fps);
	double spd_y = 1000.0 * dist_y / (config->noteobj_ttl * config->target_fps);

	out->type = from->type;
	out->pos_x = config->note_spawn.x;
	out->pos_y = config->note_spawn.y;
	out->vel_x = (right ? 1 : -1) * spd_x;
	out->vel_y = (down ? 1 : -1) * spd_y;
	out->targ_time = from->targ_time;
	out->targ_lane = from->targ_lane;
}

/* Implementing RenderObj. */

#define cmp(a, b) (fabs((a) - (b)) < 3)

void
noteobj_tick(void **note_, struct Appstate *st, RODestroy destroy_cb)
{
	struct NoteObj *note = *note_;

	if (cmp(note->pos_x, st->config.judgement_pos[note->targ_lane].x) &&
	    cmp(note->pos_y, st->config.judgement_pos[note->targ_lane].y))
		destroy_cb(note_);

	if (note->pos_x <= st->config.noteobj_radius ||
	    note->pos_x >= st->config.game_area_w - st->config.noteobj_radius)
		note->vel_x = -note->vel_x;
	if (note->pos_y <= st->config.noteobj_radius)
		note->vel_y = -note->vel_y;
	note->pos_x += note->vel_x;
	note->pos_y += note->vel_y;
}

int
noteobj_render(void **note_, struct Appstate *st)
{
	struct NoteObj *note = *note_;
	SDL_FRect rect = {
		.x = note->pos_x - st->config.noteobj_radius,
		.y = note->pos_y - st->config.noteobj_radius,
		.w = 2 * st->config.noteobj_radius,
		.h = 2 * st->config.noteobj_radius
	};
	SDL_Texture *sprite;
	switch (note->type) {
	case NOTEOBJ_PRIMARY:
		sprite = st->sprites.obj_primary;
		break;
	case NOTEOBJ_SECONDARY:
		sprite = st->sprites.obj_secondary;
		break;
	}
	SDL_RenderTexture(st->sdl_renderer, sprite, NULL, &rect);

	return 0;
}
