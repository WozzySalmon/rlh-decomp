/* section_remove_clumps 0x1e8e60: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Removes every clump from section `section`'s world. Each pass clears the cached found
 * clump and asks RpWorldForAllClumps for the first clump (clump_find_any_cb stops at it and stores it); when one is found it
 * removes it from the world; it stops when a pass finds none (verified: disassembly). */
#include "world.h"
#include "renderware.h"

void section_remove_clumps(int section)
{
    void *world = world_sections[section].world;

    do {
        found_section_clump = 0;
        RpWorldForAllClumps(world, clump_find_any_cb, 0);
        if (found_section_clump)
            RpWorldRemoveClump(world, found_section_clump);
    } while (found_section_clump);
}
