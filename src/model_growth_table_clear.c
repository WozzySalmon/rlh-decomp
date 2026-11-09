/* model_growth_table_clear 0x1815e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Zeroes the growth effect's table of registered instances and its count (2484 bytes from fx_static_instances; verified from the words). Returns 0. */
#include "fx_static.h"
#include "level.h"
#include "system.h"

int model_growth_table_clear(void)
{
    memset(fx_static_instances, 0, 2484);
    return 0;
}
