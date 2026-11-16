/* bitmap_slot_load_default 0x1e09a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * bitmap_slot_load with no chunk, no extra and flags 7 (verified from the words; the roles are the header's,
 * inferred). */
#include "bitmap.h"
#include "level_data.h"

void bitmap_slot_load_default(char *name, int a1, int slot)
{
    bitmap_slot_load(name, 0, a1, 0, slot, 7);
}
