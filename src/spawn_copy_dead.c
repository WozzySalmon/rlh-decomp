/* spawn_copy_dead 0x103218: whether a spawner slot's creature is gone: the
 * slot is empty, its record was reused (serial differs), its actor has
 * flag 1 set, or (health_counts) its health is 0 or less. Returns 1/0. */
#include "scriptent.h"

int spawn_copy_dead(SpawnSlot *slot, int health_counts)
{
    Actor *actor = slot->actor;
    int hidden;

    if ((int)actor <= 0)
        return 1;
    if (ACTOR_SERIAL(actor) != slot->serial)
        return 1;
    hidden = actor->flags & 1;
    if (hidden)
        return 1;
    if (!health_counts)
        return 0;
    return !(hidden < ACTOR_HEALTH(actor));
}
