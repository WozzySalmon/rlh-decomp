/* door_release 0x12ae98: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the door's body record's pre-update callback (the wall callback, as for the
 * invisible door; inferred). */
#include "door.h"

void door_release(Actor *actor)
{
    ((Body *)ACTOR_BODY(actor))->pre_cb = 0;
}
