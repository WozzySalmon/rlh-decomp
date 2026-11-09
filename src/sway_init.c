/* sway_init 0x19f4d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the ten records of the sway table (520 bytes, verified) and builds the sine table (verified); returns 1 (verified). */
#include "sway.h"
#include "system.h"

int sway_init(void)
{
    memset(sway_table, 0, 520);
    sway_sine_table_init();
    return 1;
}
