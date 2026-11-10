/* door_release 0x12ae98: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the word at +0xc of the door's body
 * record (the wall callback, as for the invisible door; inferred). */
#include "door.h"

void door_release(Actor *actor)
{
    *(int *)((char *)ACTOR_BODY(actor) + 0xc) = 0;
}
