/* script_effects_statics_init 0x1c7490: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * unoptimised loops' 8-byte label alignment comes from three empty do-while statements (decomp-permuter)).
 * Static constructor of the script-effect arrays of 256, 32, 32 x 2 and 32 x 4
 * objects whose constructors were emptied: only the counting loops are left (inferred from the port's note; the loops
 * are verified from the words).
 * The export's range runs on into another routine after the return (0x1c7558, not compared).
 * Its later loops are `goto` loops: the original keeps their -1 inside the loop, as a loop that loop.c never optimised
 * does; a `for` loop's -1 is hoisted (lead, pass 2: the static-init family; why the original's later loops weren't
 * optimised is open, likely the C++ static initialisers these were made from). The last outer test compares with the
 * inner loop's counter, which is -1 there, as the original does.
 * The three nudge comments mark where the original's alignment nops are: loop.c left these loops unoptimised, so the
 * 8-byte alignment of their labels comes from an empty do-while statement in the source, not from loop notes
 * (verified: each one added by decomp-permuter takes away the words that differed). */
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
