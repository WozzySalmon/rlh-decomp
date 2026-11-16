/* ring_fx_statics_init 0x1d1f08: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Static constructor of a 4 x 10 array of objects whose constructor was emptied: only the counting loops are left
 * (outer counts 3 down to 0, inner 9 down to 0: verified from the words; the array and the emptied constructor are
 * inferred). */
#include "screenfx.h"

void ring_fx_statics_init(void)
{
    int i, j;

    for (i = 3; i != -1; i--)
        for (j = 9; j != -1; j--)
            ;
}
