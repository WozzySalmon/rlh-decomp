/* state_tick 0x1b6ec0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, game_state and
 * state_frame_counter are this file's own gp-relative data, and the tick callback is spelled through the table
 * twice, not through row).
 * One update of the game state: the letterbox in
 * cinematics; while the controlled actor lives and is not flagged 0x200000,
 * polls pause and then the in-game menu; runs the state's tick callback;
 * counts the update. */
#include "state.h"
#include "actor.h"
#include "camera_actor.h"

OWN(0x410488, int game_state);              /* screen.h names it */
OWN(0x410490, int state_frame_counter);     /* state.h names it */

void state_tick(void)
{
    Actor *actor;

    if (cinematic_mode_get())
        letterbox_update();
    actor = controlled_actor;
    if (actor) {
        if (ACTOR_HEALTH(actor) > 0 && !(actor->flags & 0x200000)) {
            if (!pause_poll())
                ingame_menu_poll();
        }
    }
    /* The callback is spelled through the table again, not through row: the
     * original loads it twice and rebuilds the record's address for the call
     * (verified from the disassembly). */
    if (game_state_table[game_state].tick)
        (&game_state_table[game_state])->tick();
    state_frame_counter++;
}
