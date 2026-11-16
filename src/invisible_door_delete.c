/* invisible_door_delete 0x12dcf0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * When the door is deleted, clears the pre-update callback of the body record at
 * actor +0x160, if there is one (verified). */
#include "door.h"

void invisible_door_delete(Actor *actor)
{
    if (actor->body)
        ((Body *)actor->body)->pre_cb = 0;
}
