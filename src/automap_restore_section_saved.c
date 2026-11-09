/* automap_restore_section_saved 0x167880: UNCHECKED (match_check.py: NO MATCH, 21 words differ, ours 57 words, original 57; the original keeps the table base in s2 and 476 in s1 where ours swaps the two, and builds the explored size as andi 0xffff / srl 5 / sll 2 where ours folds it into srl 3 / andi 0x1ffc; its section and floor stores are in the order tried by permutation, the best kept). Builds one floor's section from the saved state's: game state, floor count, the geometry's vertex count, a fresh zeroed explored set, takes over the saved legend, labels and locks lists (zeroing the saved record's pointers) and points the floor at the new section (verified: disassembly). */
#include "automap.h"

void automap_restore_section_saved(int state, AutomapSection *saved, AutomapSection *sections, int floor)
{
    AutomapSection *section = &sections[floor];
    AutomapSection *old = &saved[floor];
    AutomapFloorTable *table = &automap_floor_table;

    section->state = state;
    section->floor_count = table->floor_count;
    section->vertex_count = *(unsigned short *)((char *)table->floors[floor].geometry + 0x14);
    section->explored = mem_alloc_tracked(((section->vertex_count >> 5) << 2) | 1);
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
