/* crt_run_global_ctors 0x1eb648: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 44 words, original 44; only the saved registers: the original keeps the count in s1 and the table pointer in s0, ours the reverse). Calls the static constructors of global_ctor_table, last first. When word 0
 * is -1 the count is not stored: it is the index of the last nonzero word (verified). */
#include "level_data.h"

void crt_run_global_ctors(void)
{
    long count = global_ctor_table[0];
    int i;

    if (count == -1) {
        for (count = 0; global_ctor_table[(int)(count + 1)]; count++)
            ;
    }
    for (i = (int)count; i != 0; i--)
        ((void (*)(void))global_ctor_table[i])();
}
