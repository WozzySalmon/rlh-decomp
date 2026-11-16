/* fx_quads_statics_init 0x1e0458: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The counting loops of a static constructor for an array of 95 x 6 objects whose constructor body is empty
 * (inferred: the port note; the 95 and 6 are verified from the words). */
#include "fx.h"

void fx_quads_statics_init(void)
{
    int i = 95;
    int j;

    do {
        j = 5;
        do {
            j--;
        } while (j != -1);
        i--;
    } while (i != -1);
}
