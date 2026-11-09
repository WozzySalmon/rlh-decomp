/* sections_build_initial 0x1e8d18: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fills section slot a1 from name and a3 (section_slot_init); then builds the section with chunk as its second
 * argument when it is the base world (slot 31, WORLD_BASE), or has no name, or game_state is 6; otherwise does
 * nothing more (verified: disassembly; what game state 6 is: open). */
#include "level_data.h"
#include "screen.h"

void sections_build_initial(char *name, int a1, LevelChunk *chunk, int a3)
{
    section_slot_init(name, a1, (void *)a3);
    if (a1 == WORLD_BASE || name == 0 || game_state == 6)
        section_build(a1, (int)chunk);
}
