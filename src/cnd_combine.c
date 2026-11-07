/* cnd_combine 0x1c77c0: joins a condition's six truth values: the word after each value is the operator to the next, 0 = and, non-zero = or, and binds tighter than or. Returns 0 or 1.
 * Verified against the original's branch tree over all 2^6 values x 2^5 operators (an emulation of its 509 instructions). */
#include "script.h"

int cnd_combine(CndTermsRaw terms)
{
    int run = terms.w[0] != 0;   /* the current group of and-ed values */
    int i;

    for (i = 0; i < 5; i++) {
        if (terms.w[i * 2 + 1] != 0) {
            if (run)
                return 1;
            run = terms.w[i * 2 + 2] != 0;
        } else {
            run = run && terms.w[i * 2 + 2] != 0;
        }
    }
    return run;
}
