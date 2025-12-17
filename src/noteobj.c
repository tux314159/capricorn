#include <SDL3/SDL_rect.h>
#include <stdlib.h>

#include "game_constants.h"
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
noteobj_init(struct NoteObjRepr *obj)
{
	obj->type = NOTEOBJ_PRIMARY;
	obj->quadrant = 0;
	obj->n_bounces = 0;
	obj->targ_time = 0;
	obj->targ_lane = 0;
}

void
noteobj_prepare(struct NoteObjRepr *obj, struct NoteObjCalc *out)
{
	bool right = obj->quadrant == 1 || obj->quadrant == 2;
	bool down = obj->quadrant == 2 || obj->quadrant == 3;

	int src_x = primary_source_pos.x;
	int src_y = primary_source_pos.y;
	int targ_x = judgement_pos[obj->targ_lane].x;
	int targ_y = judgement_pos[obj->targ_lane].y;

	int dist_x = 0;
	if (obj->n_bounces == 0) {
		dist_x = abs(targ_x - src_x);
	} else {
		bool n_bounces_odd = obj->n_bounces % 2;
		/* Distance to first bounce off the wall + last bounce to target. */
		if (right)
			dist_x = (GAME_AREA_W - src_x) +
				(n_bounces_odd ? GAME_AREA_W - targ_x : targ_x) -
				(2 * NOTEOBJ_RADIUS);
		else
			dist_x = src_x + /**/
				(n_bounces_odd ? targ_x : GAME_AREA_W - targ_x) -
				(2 * NOTEOBJ_RADIUS);
		/* Then the rest of the bounces. */
		if (obj->n_bounces > 1)
			dist_x += (obj->n_bounces - 1) * (GAME_AREA_W - 2 * NOTEOBJ_RADIUS);
	}

	int dist_y = 0;
	if (down)
		dist_y = targ_y - src_y;
	else
		dist_y = targ_y + src_y - 2 * NOTEOBJ_RADIUS;

	double spd_x = 1000.0 * dist_x / (NOTEOBJ_TTL * GAME_TARGET_FPS);
	double spd_y = 1000.0 * dist_y / (NOTEOBJ_TTL * GAME_TARGET_FPS);

	out->type = obj->type;
	out->vel_x = (right ? 1 : -1) * spd_x;
	out->vel_y = (down ? 1 : -1) * spd_y;
	out->targ_time = obj->targ_time;
	out->targ_lane = obj->targ_lane;
}
