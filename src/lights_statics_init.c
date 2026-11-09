/* lights_statics_init 0x1e8400: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Static constructor for a 64 x 3 array (counters start at 63 and 2, run down to -1) of objects whose constructor was emptied: only the counting loops are left
 * (inferred). */
#include "light.h"

void lights_statics_init(void)
{
    int i, j;

    i = 63;
    do {
        j = 2;
        do {
        } while (--j != -1);
    } while (--i != -1);
}
