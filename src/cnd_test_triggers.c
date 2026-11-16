/* cnd_test_triggers 0x1c8170: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since it is written
 * straight-line as its sibling conditions are: memset of a 44-byte terms record, six terms unrolled, then a copy
 * handed to cnd_combine).
 * The trigger-flag condition. Six terms, each
 * "trigger flag n equals v" (words +0x08/+0x0c, +0x14/+0x18, ... stride 3,
 * the third word of each the operator to the next), combined by
 * cnd_combine; returns the word at +0x4c if true, else the one at +0x50
 * (verified). `args` is the action record + 4. */
#include "script.h"
#include "system.h"

int cnd_test_triggers(int *args)
{
    CndTermsRaw arg;
    CndTermsRaw t;

    memset(&t, 0, sizeof(t));
    t.w[0] = trigger_get(args[2]) == args[3];
    t.w[1] = args[4];
    t.w[2] = trigger_get(args[5]) == args[6];
    t.w[3] = args[7];
    t.w[4] = trigger_get(args[8]) == args[9];
    t.w[5] = args[10];
    t.w[6] = trigger_get(args[11]) == args[12];
    t.w[7] = args[13];
    t.w[8] = trigger_get(args[14]) == args[15];
    t.w[9] = args[16];
    t.w[10] = trigger_get(args[17]) == args[18];
    arg = t;
    return cnd_combine(&arg) ? args[0x13] : args[0x14];
}
