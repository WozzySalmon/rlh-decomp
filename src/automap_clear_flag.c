/* automap_clear_flag 0x165648: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * the flag is the floor table's).
 * Clears the automap's opened flag. */
#include "automap.h"

void automap_clear_flag(void)
{
    automap_floor_table.opened = 0;
}
