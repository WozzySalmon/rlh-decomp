/* movie_player_update 0x102360: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The common script-entity update, then in
 * game sub-mode 5 (inferred: the movie has ended) clears the trigger at
 * actor +0x184 (the entity's output flag). */
#include "scriptent.h"

#include "screen.h"

void movie_player_update(Actor *actor)
{
    scriptent_update_common(actor);
    if (game_sub_mode == 5)
        trigger_set(*(int *)((char *)actor + 0x184), 0);
}
