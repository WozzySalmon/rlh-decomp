/* actor_kind_counts_reset 0x18b040: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 30 words, original 30; only register choice:
 * the original keeps the counter in a0 and the walking pointer in v1, ours the reverse).
 * Resets the 81 kind limits (kind_limits, 16 bytes each at 0x33d4d0): max 400 and mode 1, except kind 27 (max 8,
 * mode 2) and kind 59 (max 25, mode 2) (verified from the disassembly); the third word of each gets the kind's
 * number (verified; role open). */
#include "actor_create.h"

void actor_kind_counts_reset(void)
{
    KindLimit *limits;
    KindLimit *limit;
    int i;

    limits = kind_limits;
    i = 0;
    limit = limits;
    for (; i < 81; i++) {
        if (i == 27) {
            limits[27].mode = 2;
            limits[27].max = 8;
        } else if (i == 59) {
            limits[59].mode = 2;
            limits[59].max = 25;
        } else {
            limit->mode = 1;
            limit->max = 400;
        }
        *(int *)limit->unknown_08 = i;
        limit++;
    }
}
