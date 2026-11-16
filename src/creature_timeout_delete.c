/* creature_timeout_delete 0x12e500: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the final
 * return makes both actor_delete calls tail jumps, and the data block at +0x168 is built once as a base (4(base)
 * is field_16c)).
 * Deletes a creature when the egg drop timer (egg_drop_timer) has fallen under 30 and it is not chasing the
 * controlled actor (or its field_16c is -1), or when the timer is negative. */
#include "creature_update.h"
#include "egg.h"

void creature_timeout_delete(Creature *creature)
{
    int *block = &creature->template_model;   /* +0x168: the data block; field_16c is its word 1 (the original
                                                 builds this base and reads 4(base)) */

    if (egg_drop_timer < 30.0f) {
        if (creature->target != controlled_actor || block[1] == -1) {
            actor_delete((Actor *)creature);
            return;
        }
    }
    if (egg_drop_timer < 0.0f) {
        actor_delete((Actor *)creature);
        return;
    }
    return;   /* the final `return;` makes the call above a tail jump, as the original's is */
}
