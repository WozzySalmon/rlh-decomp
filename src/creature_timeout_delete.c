/* creature_timeout_delete 0x12e500: deletes a creature when the egg drop timer (egg_drop_timer) has fallen under 30 and it is not chasing the controlled actor (or its field_16c is -1), or when the timer is negative. */
#include "creature_update.h"
#include "egg.h"

void creature_timeout_delete(Creature *creature)
{
    if (egg_drop_timer < 30.0f) {
        if (creature->target != controlled_actor || creature->field_16c == -1) {
            actor_delete((Actor *)creature);
            return;
        }
    }
    if (egg_drop_timer < 0.0f)
        actor_delete((Actor *)creature);
}
