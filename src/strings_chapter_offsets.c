/* strings_chapter_offsets 0x1de408: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Scans the item-name table (words, until one is 19123 or more) for seven marker values (15994, 17390, 18001,
 * 18096, 18154, 18505, 18788) and stores, per marker, its index minus a constant into the matching chapter offset
 * word read by string_lookup (verified from the words; roles inferred). */
#include "strings.h"
#include "container.h"

void strings_chapter_offsets(void)
{
    int i = 0;

    while (((unsigned int *)item_names)[i] < 19123) {
        unsigned int w = ((unsigned int *)item_names)[i];

        if (w == 15994)
            string_offset_from_88 = i - 135;
        else if (w == 17390)
            string_offset_from_d6 = i - 213;
        else if (w == 18001)
            string_offset_from_fe = i - 253;
        else if (w == 18096)
            string_offset_from_105 = i - 260;
        else if (w == 18154)
            string_offset_from_10a = i - 265;
        else if (w == 18505)
            string_offset_from_11f = i - 286;
        else if (w == 18788)
            string_offset_from_135 = i - 308;
        i++;
    }
}
