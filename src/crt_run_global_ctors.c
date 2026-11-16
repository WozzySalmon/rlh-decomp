/* crt_run_global_ctors 0x1eb648: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 * Calls the static constructors of global_ctor_table, last first. When word 0
 * is -1 the count is not stored: it is the index of the last nonzero word (verified). */
#include "level_data.h"

void crt_run_global_ctors(void)
{
    long count = global_ctor_table[0];
    int i;
    long last;   /* the count again, for the calls: with it and the block below, the count and the table
                    pointer are saved in the original's registers (decomp-permuter, 2026-11-10) */

    if (count == -1) {
        for (count = 0; global_ctor_table[(int)(count + 1)]; count++)
            ;
    }
    last = count;
    do {
        for (i = (int)last; i != 0; i--)
            ((void (*)(void))global_ctor_table[i])();
    } while (0);
}
