/* invisible_door_delete 0x12dcf0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * When the door is deleted, clears the word at +0xc of the record at actor +0x160 if there is one (verified). */
#include "door.h"

void invisible_door_delete(Actor *actor)
{
    if (actor->body)
        *(int *)((char *)actor->body + 0xc) = 0;
}
