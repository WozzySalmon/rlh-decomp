/* automap_state_restore 0x168140: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Restores the automap state on entering a level: if no cached state exists it finds the level's marker state and
 * builds the sections from it, else reattaches the cached one (verified: disassembly). */
#include "automap.h"

void automap_state_restore(int state)
{
    AutomapNode *node = 0;
    AutomapNode *marker = 0;

    if (automap_state_find(state, &node) == 0) {
        automap_restore_level_marker(state, &marker);
        automap_restore_sections(state, node, marker);
    } else {
        automap_restore_visited(state, node);
    }
}
