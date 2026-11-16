/* automap_restore_visited 0x167cc0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Points each floor's section record, vertex count and explored set at the saved state's array entries (verified:
 * disassembly). */
#include "automap.h"

void automap_restore_visited(int state, AutomapNode *node)
{
    AutomapSection *section = node->data;
    int i;

    for (i = 0; i < automap_floor_table.floor_count; i++) {
        automap_floor_table.floors[i].vertex_count = section->vertex_count;
        automap_floor_table.floors[i].section = section;
        automap_floor_table.floors[i].explored = section->explored;
        section++;
    }
}
