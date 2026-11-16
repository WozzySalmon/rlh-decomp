/* automap_state_find 0x167d10: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Finds the cached section array of the current game state; when a save is loading in mode 3 or 4 it only looks it
 * up. Otherwise, if none exists it allocates a zeroed array (one 0x40 record per floor) and adds it. *out gets the
 * list node; returns 1 if it already existed (or a save is loading), else 0 (verified: disassembly). The first
 * argument is not used (inferred). */
#include "automap.h"
#include "level.h"
#include "screen.h"

int automap_state_find(int state, AutomapNode **out)
{
    int loading = 0;

    if (save_get_load_mode() == 3 || save_get_load_mode() == 4)
        loading = 1;
    if (loading) {
        *out = list_find(&automap_states, &game_state);
        return 1;
    } else {
        void *sections;

        *out = list_find(&automap_states, &game_state);
        if (*out)
            return 1;
        sections = mem_alloc_tracked(automap_floor_table.floor_count << 6);
        memset(sections, 0, automap_floor_table.floor_count << 6);
        list_add(&automap_states, 0, sections);
        *out = automap_states.head;
        return 0;
    }
}
