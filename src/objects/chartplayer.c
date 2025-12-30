#include "objects/chartplayer.h"
#include "appstate.h"
#include "controller.h"
#include "objects/judgement.h"
#include <stdlib.h>

void
chartplayer_tick(void **player_)
{
	struct ChartPlayer *player = *player_;
	struct Appstate *st = ctrl_get_appstate(player_);
	int start_tick = ((struct Judgement *)player->judge->obj)->start_tick;
	while (
		player->next_note < player->chart->n_notes &&
		st->tick ==
			start_tick +
				((uint64_t)(player->chart->notes[player->next_note].targ_time -
	                        st->config.noteobj_ttl) *
	             st->config.target_fps) /
					1000
	) {
		struct NoteObj *out = malloc(sizeof(*out)); /* fix ltr */
		noteobj_from_repr(
			out, player->chart->notes + player->next_note++, &st->config
		);
		struct Object *note = controller_add(
			&st->controller,
			out,
			(struct ObjVtable){.handle_event = noteobj_handle_event,
		                       .tick = noteobj_tick,
		                       .render = noteobj_render}
		);
		object_register_signal(
			player->judge, note, "hit", judgement_note_hit_cb
		);
	}
}
