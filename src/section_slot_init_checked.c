/* section_slot_init_checked 0x1e8ce8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Initialises section slot `section` (name given, pool 0) unless it is the base world, slot 31 (WORLD_BASE);
 * returns 1 for the base world, else 0 (verified: disassembly). */
#include "level_data.h"

int section_slot_init_checked(char *name, int section)
{
    if (section != WORLD_BASE) {
        section_slot_init(name, section, 0);
        return 0;
    }
    return 1;
}
