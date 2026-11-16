/* script_effects_statics_init 0x1c7490: byte for byte the original's (match_check.py: MATCH, 2026-11-15, with the
 * unoptimised loops' alignment nops reproduced by empty do-while statements).
 * Static constructor of the script-effect arrays of 256, 32, 32 x 2 and 32 x 4 objects whose constructors were
 * emptied, so only the counting loops are left (inferred from the port's note; the loops are verified from the
 * words).
 * The b and c loops and the nested e/f loop are `goto` loops, which the loop optimiser never saw, so their -1
 * stays inside the loop. A do-while of the same shape hoists it into a preheader and loses the match (34 words
 * differ for b, 23 for c, 12 for e/f). The last outer test compares e with the inner loop's counter, which is -1
 * there, as the original does.
 * Each nudge comment marks an alignment nop of the original. An unoptimised loop gets none from the optimiser, so
 * an empty do-while in the source supplies it (verified: without the one before next_c, 4 words differ).
 * The export's range runs on into another routine after the return (0x1c7558, not compared). */
#include "fx.h"

void script_effects_statics_init(void)
{
    int a;
    int b;
    int c, d;
    int e, f;

    for (a = 255; a != -1; a--)
        ;
    b = 31;
next_b:
    b--;
    if (b != -1)
        goto next_b;
    c = 31;
    do { } while (0);   /* nudge: the alignment nop the original has before next_c (+0x4c) */
next_c:
    for (d = 1; d != -1; d--)
        do { } while (0);   /* nudge: the alignment nops the original keeps in this loop body (+0x5c) */
    c--;
    if (c != -1)
        goto next_c;
    e = 31;
next_e:
    f = 3;
    do { } while (0);   /* nudge: the alignment nop the original has before next_f (+0x94) */
next_f:
    f--;
    if (f != -1)
        goto next_f;
    e--;
    if (e != f)
        goto next_e;
}
