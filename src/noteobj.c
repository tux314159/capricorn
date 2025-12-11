#include <SDL3/SDL_rect.h>
#include <stdlib.h>

#include "game_constants.h"
#include "noteobj.h"

const int noteobj_ttl = 3000;

/* First four lanes are primary, last four are secondary  */
const SDL_Point judgement_pos[] = {
	{128, 580},
	{256, 580},
	{384, 580},
	{512, 580},
	{32, 500},
	{64, 500},
	{576, 500},
	{608, 500},
};

/* X-coord MUST be in the center for the math to work! */
const SDL_Point primary_source_pos = {320, 120};

void
noteobj_init(struct NoteObj *obj)
{
	obj->type = NOTEOBJ_PRIMARY;
	obj->quadrant = 0;
	obj->targ_bounces = 0;
	obj->targ_time = 0;
	obj->targ_lane = 0;
}

#define FROM_RAD(theta) ((theta) * 3600.0 / (2 * SDL_PI_D))

void
noteobj_to_calc(struct NoteObj *obj, struct NoteObjCalc *out)
{
	int src_x = primary_source_pos.x;
	int src_y = primary_source_pos.y;
	int targ_x = judgement_pos[obj->targ_lane].x;
	int targ_y = judgement_pos[obj->targ_lane].y;

	int dist_x = abs(src_x - targ_x);
	int dist_y = obj->quadrant == 0 || obj->quadrant == 1 ? targ_y - src_y
														  : targ_y + src_y;
	/* Projected triangle of path */
	/* HELP: DOESN'T WORK if object goes up */
	int proj_b = obj->targ_bounces * GAME_AREA_W +
		(obj->targ_bounces % 2 == 0 ? dist_x : -dist_x);
	int proj_h = dist_y;

	int angle = FROM_RAD(SDL_acos((double)proj_h / (double)proj_b));
	int speed_x = proj_b / noteobj_ttl;
	int speed_y = proj_h / noteobj_ttl;

	out->type = obj->type;
	switch (obj->quadrant) {
	case 0: /* top-left */
	}

	/* HELP: realised you have to consider size of object... */

	out->angle = angle;
}
