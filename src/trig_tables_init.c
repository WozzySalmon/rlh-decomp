/* trig_tables_init 0x1b7780: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Builds the sine, cosine and tangent tables once (verified: the flag at 0x4104b0 is set first,
 * then 2048 steps of i * 2pi * (1/2048) go through sinf, cosf and tanf). */
#include "maths.h"
#include "system.h"

OWN(0x4104b0, int trig_tables_built);   /* set once the tables are filled (verified) */

void trig_tables_init(void)
{
    int i;
    float angle;

    if (trig_tables_built)
        return;
    trig_tables_built = 1;
    for (i = 0; i < 2048; i++) {
        angle = (float)i * 6.2831855f * 0.00048828125f;
        sin_table[i] = sinf(angle);
        cos_table[i] = cosf(angle);
        tan_table[i] = tanf(angle);
    }
}
