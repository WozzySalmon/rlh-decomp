/* broken_door_delete 0x1e83f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * When the broken door is deleted, clears the word at +0xc of the record its body pointer (+0x160) names
 * (verified: disassembly; what that record is: open). */
#include "broken_door.h"

void broken_door_delete(Actor *actor)
{
    ((int *)actor->body)[3] = 0;
}
