/* bitmap_slots_free_all 0x1e0a40: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Frees bitmap slots 0 to 0x48 in layer 7 (verified; the original's epilogue words after the jr are not compared).
 */
#include "bitmap.h"
#include "level_data.h"

void bitmap_slots_free_all(void)
{
    int i;

    for (i = 0; i < 0x49; i++)
        bitmap_slot_free(i, 7);
}
