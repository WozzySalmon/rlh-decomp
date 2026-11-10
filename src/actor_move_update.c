/* actor_move_update 0x102270: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The actor mover's update is the common
 * script-entity update (a tail jump). */
#include "scriptent.h"

void actor_move_update(Actor *actor)
{
    scriptent_update_common(actor);
}
