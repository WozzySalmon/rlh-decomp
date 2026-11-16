/* cnd_combine 0x1c77c0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since it is the
 * original's own tree: the five operators' tests pick one of 32 leaves, each the and-groups of that combination
 * written with && and ||, in the original's block order; and the record is read through the pointer the caller
 * passes, as the original does).
 * Joins a condition's six truth values: the word after each value is the
 * operator to the next, 0 = and, non-zero = or, and binds tighter than or.
 * Returns 0 or 1.
 * Written as the original is: its 509 words hold one leaf for each of the 32
 * combinations of the five operators, with the operators' tests forming the
 * tree above them. The block order is the original's (a later operator's
 * subtree comes first, and the all-and leaf is inline after the entry), which
 * is why the leaves are reached by goto; each leaf writes out the and-groups
 * of its combination, && binding tighter than ||.
 * The record is read through the pointer the caller passes: the original
 * loads 0(a0)..40(a0) and has no frame, which a by-value CndTermsRaw parameter
 * cannot give (EE GCC 2.9 copies such a parameter into the frame, 48 bytes).
 * Its six callers hand over a copy of their record and take its address,
 * which compiles to the words they had before.
 * Verified against the original's branch tree over all 2^6 values x 2^5
 * operators (an emulation of its 509 instructions).
 */
#include "script.h"

int cnd_combine(CndTermsRaw *terms)
{
    int *w = terms->w;
    int r;

    if (w[1]) goto s_0;
    if (w[3]) goto s_1;
    if (w[5]) goto s_2;
    if (w[7]) goto s_3;
    if (w[9]) goto s_4;
    r = w[0] && w[2] && w[4] && w[6] && w[8] && w[10];
out:
    return r;
s_4:
    r = w[0] && w[2] && w[4] && w[6] && w[8] || w[10];
    goto out;
s_3:
    if (w[9]) goto s_3_4;
    r = w[0] && w[2] && w[4] && w[6] || w[8] && w[10];
    goto out;
s_3_4:
    r = w[0] && w[2] && w[4] && w[6] || w[8] || w[10];
    goto out;
s_2:
    if (w[7]) goto s_2_3;
    if (w[9]) goto s_2_4;
    r = w[0] && w[2] && w[4] || w[6] && w[8] && w[10];
    goto out;
s_2_4:
    r = w[0] && w[2] && w[4] || w[6] && w[8] || w[10];
    goto out;
s_2_3:
    if (w[9]) goto s_2_3_4;
    r = w[0] && w[2] && w[4] || w[6] || w[8] && w[10];
    goto out;
s_2_3_4:
    r = w[0] && w[2] && w[4] || w[6] || w[8] || w[10];
    goto out;
s_1:
    if (w[5]) goto s_1_2;
    if (w[7]) goto s_1_3;
    if (w[9]) goto s_1_4;
    r = w[0] && w[2] || w[4] && w[6] && w[8] && w[10];
    goto out;
s_1_4:
    r = w[0] && w[2] || w[4] && w[6] && w[8] || w[10];
    goto out;
s_1_3:
    if (w[9]) goto s_1_3_4;
    r = w[0] && w[2] || w[4] && w[6] || w[8] && w[10];
    goto out;
s_1_3_4:
    r = w[0] && w[2] || w[4] && w[6] || w[8] || w[10];
    goto out;
s_1_2:
    if (w[7]) goto s_1_2_3;
    if (w[9]) goto s_1_2_4;
    r = w[0] && w[2] || w[4] || w[6] && w[8] && w[10];
    goto out;
s_1_2_4:
    r = w[0] && w[2] || w[4] || w[6] && w[8] || w[10];
    goto out;
s_1_2_3:
    if (w[9]) goto s_1_2_3_4;
    r = w[0] && w[2] || w[4] || w[6] || w[8] && w[10];
    goto out;
s_1_2_3_4:
    r = w[0] && w[2] || w[4] || w[6] || w[8] || w[10];
    goto out;
s_0:
    if (w[3]) goto s_0_1;
    if (w[5]) goto s_0_2;
    if (w[7]) goto s_0_3;
    if (w[9]) goto s_0_4;
    r = w[0] || w[2] && w[4] && w[6] && w[8] && w[10];
    goto out;
s_0_4:
    r = w[0] || w[2] && w[4] && w[6] && w[8] || w[10];
    goto out;
s_0_3:
    if (w[9]) goto s_0_3_4;
    r = w[0] || w[2] && w[4] && w[6] || w[8] && w[10];
    goto out;
s_0_3_4:
    r = w[0] || w[2] && w[4] && w[6] || w[8] || w[10];
    goto out;
s_0_2:
    if (w[7]) goto s_0_2_3;
    if (w[9]) goto s_0_2_4;
    r = w[0] || w[2] && w[4] || w[6] && w[8] && w[10];
    goto out;
s_0_2_4:
    r = w[0] || w[2] && w[4] || w[6] && w[8] || w[10];
    goto out;
s_0_2_3:
    if (w[9]) goto s_0_2_3_4;
    r = w[0] || w[2] && w[4] || w[6] || w[8] && w[10];
    goto out;
s_0_2_3_4:
    r = w[0] || w[2] && w[4] || w[6] || w[8] || w[10];
    goto out;
s_0_1:
    if (w[5]) goto s_0_1_2;
    if (w[7]) goto s_0_1_3;
    if (w[9]) goto s_0_1_4;
    r = w[0] || w[2] || w[4] && w[6] && w[8] && w[10];
    goto out;
s_0_1_4:
    r = w[0] || w[2] || w[4] && w[6] && w[8] || w[10];
    goto out;
s_0_1_3:
    if (w[9]) goto s_0_1_3_4;
    r = w[0] || w[2] || w[4] && w[6] || w[8] && w[10];
    goto out;
s_0_1_3_4:
    r = w[0] || w[2] || w[4] && w[6] || w[8] || w[10];
    goto out;
s_0_1_2:
    if (w[7]) goto s_0_1_2_3;
    if (w[9]) goto s_0_1_2_4;
    r = w[0] || w[2] || w[4] || w[6] && w[8] && w[10];
    goto out;
s_0_1_2_4:
    r = w[0] || w[2] || w[4] || w[6] && w[8] || w[10];
    goto out;
s_0_1_2_3:
    if (w[9]) goto s_0_1_2_3_4;
    r = w[0] || w[2] || w[4] || w[6] || w[8] && w[10];
    goto out;
s_0_1_2_3_4:
    r = w[0] || w[2] || w[4] || w[6] || w[8] || w[10];
    return r;
}
