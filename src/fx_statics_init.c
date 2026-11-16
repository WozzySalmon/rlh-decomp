/* fx_statics_init 0x1c7568: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * static constructor of an array of 10 objects whose constructor was emptied: only the counting loop is left
 * (inferred from the port's note; the loop is verified from the words). */
#include "fx.h"

void fx_statics_init(void)
{
    int i;

    for (i = 9; i != -1; i--)
        ;
}
