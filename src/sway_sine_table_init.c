/* sway_sine_table_init 0x19f1e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * fills the 1024-entry sine table with sin(2 pi i / 1024) (verified from the words and the port's note). */
#include "sway.h"
#include "system.h"

void sway_sine_table_init(void)
{
    int i;

    for (i = 0; i < 1024; i++)
        sway_sine_table[i] = sinf((float)i * (1.0f / 1024.0f) * 6.2831855f);
}
