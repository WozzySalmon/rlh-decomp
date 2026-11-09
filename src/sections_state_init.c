/* sections_state_init 0x1e8638: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the 0x1600-byte block of 32 section slots at 0x3c49e0, points world_sections at it and sets the flags of
 * slots 29 down to 0 to SECTION_UNNEEDED (verified: disassembly). */
#include "world.h"
#include "system.h"

void sections_state_init(void)
{
    int i;
    unsigned short *flags;

    memset(section_slots, 0, sizeof(section_slots));
    world_sections = section_slots;
    flags = &section_slots[29].flags;
    for (i = 29; i >= 0; i--) {
        *flags = SECTION_UNNEEDED;
        flags -= sizeof(WorldSection) / 2;
    }
}
