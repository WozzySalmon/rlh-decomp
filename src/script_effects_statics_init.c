/* script_effects_statics_init 0x1c7490: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 48 words, original
 * 50; the original's two outer loops start 8-byte aligned, a nop before each, as loops with loop notes do, but loop.c did
 * not optimise them (their -1s stay inside): a `for` gives the alignment and hoists the -1s, a `goto` loop neither).
 * Static constructor of the script-effect arrays of 256, 32, 32 x 2 and 32 x 4 objects whose constructors were
 * emptied: only the counting loops are left (inferred from the port's note; the loops are verified from the words).
 * The export's range runs on into another routine after the return (0x1c7558, not compared).
 * Its later loops are `goto` loops: the original keeps their -1 inside the loop, as a loop that loop.c never optimised does; a `for` loop's -1 is hoisted (lead, pass 2: the static-init family; why the original's later loops weren't optimised is open, likely the C++ static initialisers these were made from). The last outer test compares with the inner loop's counter, which is -1 there, as the original does. */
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
next_c:
    for (d = 1; d != -1; d--)
        ;
    c--;
    if (c != -1)
        goto next_c;
    e = 31;
next_e:
    f = 3;
next_f:
    f--;
    if (f != -1)
        goto next_f;
    e--;
    if (e != f)
        goto next_e;
}
