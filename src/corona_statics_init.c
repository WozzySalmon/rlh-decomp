/* corona_statics_init 0x1ae9b0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * What is left of a static constructor loop over 256 objects whose constructor is empty: only the counting loop (verified from the words). */
#include "corona.h"

void corona_statics_init(void)
{
    int i;

    for (i = 255; i != -1; i--)
        ;
}
