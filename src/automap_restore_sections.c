/* automap_restore_sections 0x167a88: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Builds the new state's section records from the marker's saved ones: with no marker, all fresh; with the same
 * floor count, all from the saved; with fewer saved floors, those from the saved and the rest fresh; with more,
 * the first floors from the saved. Then the marker's node is removed from the cache and its sections freed
 * (verified: disassembly). */
#include "automap.h"

void automap_restore_sections(int state, AutomapNode *node, AutomapNode *marker)
{
    AutomapSection *sections;
    AutomapSection *old;
    AutomapNode *prev;
    int i;

    if (marker != 0) {
        sections = node->data;
        old = marker->data;
        i = 0;
        if (automap_floor_table.floor_count == old->floor_count) {
            for (i = 0; i < automap_floor_table.floor_count; i++)
                automap_restore_section_saved(state, old, sections, i);
        } else if (old->floor_count < automap_floor_table.floor_count) {
            for (i = 0; i < old->floor_count; i++)
                automap_restore_section_saved(state, old, sections, i);
            for (i = old->floor_count; i < automap_floor_table.floor_count; i++)
                automap_restore_section_new(state, sections, i);
        } else {
            for (i = 0; i < automap_floor_table.floor_count; i++)
                automap_restore_section_saved(state, old, sections, i);
        }
        sections = 0;
        prev = automap_states.head;
        if (prev == marker) {
            list_remove(&automap_states, 0, (void **)&sections);
        } else {
            while (prev->next != marker)
                prev = prev->next;
            list_remove(&automap_states, prev, (void **)&sections);
        }
        automap_free_sections(sections);
    } else {
        AutomapSection *fresh = node->data;

        for (i = 0; i < automap_floor_table.floor_count; i++)
            automap_restore_section_new(state, fresh, i);
    }
}
