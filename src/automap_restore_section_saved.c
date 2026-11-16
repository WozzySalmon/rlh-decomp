/* automap_restore_section_saved 0x167880: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Builds one floor's section from the saved state's: game state, floor count, the geometry's vertex count, a fresh
 * zeroed explored set, takes over the saved legend, labels and locks lists (zeroing the saved record's pointers)
 * and points the floor at the new section (verified: disassembly). Two source details fix the words: the floor
 * count is read before the state (the original materialises the floor table's base in the prologue first), and the
 * explored set is sized with a divide, `vertex_count / 32 * 4 | 1`, not shifts: the unsigned divide of the 16-bit
 * field keeps the original's `andi 0xffff` before `srl 5`/`sll 2`. */
#include "automap.h"

void automap_restore_section_saved(int state, AutomapSection *saved, AutomapSection *sections, int floor)
{
    AutomapSection *section = &sections[floor];
    AutomapSection *old = &saved[floor];
    AutomapFloorTable *table = &automap_floor_table;

    section->floor_count = table->floor_count;
    section->state = state;
    /* the vertex count's low half, as the original's lhu reads it */
    section->vertex_count = *(unsigned short *)&((RpGeometry *)table->floors[floor].geometry)->numVertices;
    section->explored = mem_alloc_tracked(((section->vertex_count / 32) * 4) | 1);
    memset(section->explored, 0, ((section->vertex_count >> 5) + 1) << 2);
    section->legend = old->legend;
    table->floors[floor].section = section;
    section->labels = old->labels;
    table->floors[floor].vertex_count = section->vertex_count;
    section->locks = old->locks;
    old->legend = 0;
    old->labels = 0;
    old->locks = 0;
    table->floors[floor].explored = section->explored;
}
