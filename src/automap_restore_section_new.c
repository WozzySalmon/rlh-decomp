/* automap_restore_section_new 0x167968: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Builds one floor's fresh section: game state, floor count, the geometry's vertex count (geometry +0x14), three
 * empty lists (legend, labels, locks) and a zeroed explored set, and points the floor at it (verified:
 * disassembly). The explored set is allocated (words << 2) | 1 bytes, as the original does (inferred as its slip).
 */
#include "automap.h"

void automap_restore_section_new(int state, AutomapSection *sections, int floor)
{
    AutomapSection *section = &sections[floor];
    AutomapFloorTable *table = &automap_floor_table;

    section->floor_count = table->floor_count;
    section->state = state;
    /* the vertex count's low half, as the original's lhu reads it */
    section->vertex_count = *(unsigned short *)&((RpGeometry *)table->floors[floor].geometry)->numVertices;
    section->legend = mem_alloc_tracked(20);
    section->labels = mem_alloc_tracked(20);
    section->locks = mem_alloc_tracked(20);
    list_init(section->legend, automap_free_item, (int (*)(void *, void *))automap_name_empty);
    list_init(section->labels, automap_free_item_labels, 0);
    list_init(section->locks, automap_free_item_none, (int (*)(void *, void *))automap_lock_compare);
    section->explored = mem_alloc_tracked(((section->vertex_count >> 5) << 2) | 1);
    memset(section->explored, 0, ((section->vertex_count >> 5) + 1) << 2);
    table->floors[floor].section = section;
    table->floors[floor].vertex_count = section->vertex_count;
    table->floors[floor].explored = section->explored;
}
