/* string_lookup 0x1de578: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A pointer to string `id` of an offset table; for the item-name table, ids from 0x88 up first get the chapter's
 * offset added to the index. */
#include "container.h"
#include "strings.h"

char *string_lookup(void *table, int id)
{
    int *offsets = (int *)table;

    if (table == (void *)item_names && id >= 0x88) {
        int off;

        if (id >= 0x135)
            off = string_offset_from_135;
        else if (id >= 0x11f)
            off = string_offset_from_11f;
        else if (id >= 0x10a)
            off = string_offset_from_10a;
        else if (id >= 0x105)
            off = string_offset_from_105;
        else if (id >= 0xfe)
            off = string_offset_from_fe;
        else if (id >= 0xd6)
            off = string_offset_from_d6;
        else
            off = string_offset_from_88;
        id += off;
    }
    return strings_res + offsets[id];
}
