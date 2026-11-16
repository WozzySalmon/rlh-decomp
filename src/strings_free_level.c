/* strings_free_level 0x1de620: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; it returns the
 * loop index, -1).
 * Clears the decal pool and the smoke streak slots, then frees level_text_records[count-1 .. 0].buffer, clearing
 * each and counting level_text_count down (verified). */
#include "level.h"
#include "strings.h"
#include "decal.h"
#include "mem.h"

OWN(0x410780, int level_text_count);   /* strings.h: the count of level_text_records in use (inferred) */

int strings_free_level(void)
{
    int i;

    decal_clear();
    strings_level_table_clear();
    for (i = level_text_count - 1; i >= 0; i--) {
        mem_free_tracked(level_text_records[i].buffer);
        level_text_records[i].buffer = 0;
        level_text_count--;
    }
    return i;
}
