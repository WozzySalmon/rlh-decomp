/* maths_tables_init 0x1b7860: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Resets VU0/VIF0 to their defaults, then tail-calls trig_tables_init (inferred from the callees' names). */
#include "maths.h"

void maths_tables_init(void)
{
    vu0_vif0_reset_and_load_defaults();
    trig_tables_init();
}
