#include <SDL3_mixer/SDL_mixer.h>
#include <stdio.h>

#include "appstate.h"
#include "controller.h"
#include "objects/chartplayer.h"
#include "objects/judgement.h"
#include "util.h"

void
chartplayer_tick(void **player_)
{
	struct ChartPlayer *player = *player_;
	struct Appstate *st = ctrl_get_appstate(player_);
	/* Notes must be in order of spawn! */
	while (player->next_note < player->chart->n_notes &&
	       st->tick ==
	           player->start_tick +
	               ms_to_ticks(
					   player->chart->notes[player->next_note].targ_time -
						   st->config.noteobj_ttl,
					   st->config.target_fps
				   )) {
		struct NoteObj *out = xmalloc(sizeof(*out)); /* fix ltr */
		noteobj_from_repr(
			out,
			player->chart->notes + player->next_note++,
			&st->config
		);
		struct Object *note = controller_add(
			&st->controller,
			player_,
			out,
			(struct ObjVtable){.handle_event = noteobj_handle_event,
		                       .tick = noteobj_tick,
		                       .render = noteobj_render}
		);
		object_register_signal(
			player->judge,
			note,
			"note:hit",
			judgement_note_hit_cb
		);
		object_register_signal(
			player->judge,
			note,
			"note:rel",
			judgement_note_rel_cb
		);
	}
}
