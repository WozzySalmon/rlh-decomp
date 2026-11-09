/* script_effects_statics_init 0x1c7490: UNCHECKED (match_check.py: NO MATCH, 32 words differ, ours 52 words, original 50; the first loop matches, the second loop of the original keeps its -1 in the loop and counts in v1, ours hoists it, and the nested loops differ likewise). static constructor of the script-effect arrays of 256, 32, 31 x 2 and 31 x 4 objects whose constructors were emptied: only the counting loops are left (inferred from the port's note; the loops are verified from the words). The export's range runs on into another routine after the return (0x1c7558, not compared). */
#include "fx.h"

void script_effects_statics_init(void)
{
    int a;
    int b;
    int c, d;
    int e, f;

    for (a = 255; a != -1; a--)
        ;
    for (b = 31; b != -1; b--)
        ;
    for (c = 31; c != -1; c--)
        for (d = 1; d != -1; d--)
            ;
    for (e = 31; e != -1; e--)
        for (f = 3; f != -1; f--)
            ;
}
