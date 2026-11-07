/* state_tick 0x1b6ec0: one update of the game state: the letterbox in
 * cinematics; while the controlled actor lives and is not flagged 0x200000,
 * polls pause and then the in-game menu; runs the state's tick callback;
 * counts the update. */
#include "state.h"
#include "actor.h"
#include "camera_actor.h"

void state_tick(void)
{
    Actor *actor;
    GameStateRow *row;

    if (cinematic_mode_get())
        letterbox_update();
    actor = controlled_actor;
    if (actor) {
        if (ACTOR_HEALTH(actor) > 0 && !(actor->flags & 0x200000)) {
            if (!pause_poll())
                ingame_menu_poll();
        }
    }
    row = &game_state_table[game_state];
    if (row->tick)
        row->tick();
    state_frame_counter++;
}
