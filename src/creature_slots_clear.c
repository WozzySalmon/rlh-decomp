/* creature_slots_clear 0x11cb88: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Clears the 16 blast slots (0x1c0 bytes at 0x412360).
 * (verified: the disassembly is a memset tail call with these arguments). */
#include "creature.h"
#include "system.h"

void creature_slots_clear(void)
{
    memset(creature_blast_slots, 0, 448);
}
