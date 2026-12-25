/* broken_door_init 0x1e6ed0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Starts a broken-door actor (verified: disassembly): deletes it when the door actor its declaration index names is missing,
 * otherwise clears its state words and picks a random delay between its two limits. */
#include "broken_door.h"

void broken_door_init(Actor *actor)
{
    BrokenDoorData *d = BROKEN_DOOR_DATA(actor);

    if (actor_by_decl_index(d->door_decl) == 0)
        actor_delete(actor);
    d->state = 0;
    d->dent_count = 0;
    d->finished = 0;
    d->delay = rand_float_range(d->delay_min, d->delay_max);
}
