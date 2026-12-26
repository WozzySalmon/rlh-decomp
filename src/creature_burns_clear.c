/* creature_burns_clear 0x11c988: Clears the burning-effect table (0x1a0 bytes at 0x2b5690). (verified: the disassembly
 * is a memset tail call with these arguments). */
#include "creature.h"
#include "system.h"

void creature_burns_clear(void)
{
    memset(creature_burn_table, 0, 416);
}
