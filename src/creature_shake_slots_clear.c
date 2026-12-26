/* creature_shake_slots_clear 0x1159f8: Clears the four camera-shake slots (0x50 bytes at 0x412310). (verified: the
 * disassembly is a memset tail call with these arguments). */
#include "creature.h"
#include "system.h"

void creature_shake_slots_clear(void)
{
    memset(creature_shake_slots, 0, 80);
}
