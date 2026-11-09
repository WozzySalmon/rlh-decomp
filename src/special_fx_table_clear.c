/* special_fx_table_clear 0x1c2a68: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the special-effect table (0x900 bytes), the instance slots (0x1400 bytes) and the table's entry count; returns 0 (verified from the words). */
#include "special_fx.h"
#include "system.h"

OWN(0x410544, int special_fx_table_count);   /* entries in special_fx_table (verified: special_fx_table_load adds one per entry) */

int special_fx_table_clear(void)
{
    memset(special_fx_table, 0, 0x900);
    memset(special_fx_slots, 0, 0x1400);
    special_fx_table_count = 0;
    return 0;
}
