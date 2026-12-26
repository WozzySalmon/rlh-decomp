/* creature_jumps_clear 0x1169f8: Clears the creature jump table (0x600 bytes at 0x4118d0). (verified: the disassembly
 * is a memset tail call with these arguments). */
#include "creature.h"
#include "system.h"

void creature_jumps_clear(void)
{
    memset(creature_jumps, 0, 1536);
}
