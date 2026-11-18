/* automap_free_sections 0x1650e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; the export's
 * range runs 12 words further: three small routines it merged in, not this function).
 * The free callback of automap_states: given one state's section array (NULL: nothing), frees from the last record
 * back to the first each one's explored bit set and its three lists (locks, labels, legend: emptied, then freed),
 * then the array, inside memory layer 3 (verified: disassembly). The export's range also holds three small
 * routines after it (0x1651c8 and 0x1651d0, each a jump to mem_free_tracked; 0x1651d8, an empty routine; then
 * automap_state_compare at 0x1651e0), which this file does not replace. */
#include "automap.h"
#include "save.h"

void automap_free_sections(void *sections_array)
{
    AutomapSection *sections = sections_array;
    AutomapSection *section;
    int i;

    if (sections) {
        mem_layer_push(3, 0);
        section = &sections[sections->floor_count - 1];
        for (i = section->floor_count - 1; i >= 0; i--, section--) {
            if (section->explored) {
                mem_free_tracked(section->explored);
                section->explored = 0;
            }
            if (section->legend) {
                list_free_all(section->locks);
                mem_free_tracked(section->locks);
                list_free_all(section->labels);
                mem_free_tracked(section->labels);
                list_free_all(section->legend);
                mem_free_tracked(section->legend);
            }
        }
        mem_free_tracked(sections);
        mem_layer_pop(3);
    }
}

/* The next four routines have no export entry: the export folds them into automap_free_sections' range, so they
 * are written here, in the original's order (verified from the words). */

/* automap_free_item 0x1651c8: the legend list's free callback: frees the item. */
void automap_free_item(void *item)
{
    mem_free_tracked(item);
}

/* automap_free_item_labels 0x1651d0: the label list's free callback, the same. */
void automap_free_item_labels(void *item)
{
    mem_free_tracked(item);
}

/* automap_free_item_none 0x1651d8: the lock list's free callback: frees nothing. */
void automap_free_item_none(void *item)
{
}

/* automap_state_compare 0x1651e0: 1 when the two records' first words (the game state) are equal; installed by
 * automap_reset_cache. */
int automap_state_compare(void *a, void *b)
{
    return *(int *)a == *(int *)b;
}
