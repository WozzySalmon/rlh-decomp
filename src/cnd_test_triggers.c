/* cnd_test_triggers 0x1c8170: the trigger-flag condition. Six terms, each
 * "trigger flag n equals v" (words +0x08/+0x0c, +0x14/+0x18, ... stride 3,
 * the third word of each the operator to the next), combined by
 * cnd_combine; returns the word at +0x4c if true, else the one at +0x50
 * (verified). `args` is the action record + 4. */
#include "script.h"

int cnd_test_triggers(int *args)
{
    CndTermsRaw t;
    int i;

    for (i = 0; i < 6; i++) {
        t.w[i * 2] = trigger_get(args[2 + i * 3]) == args[3 + i * 3];
        if (i < 5)
            t.w[i * 2 + 1] = args[4 + i * 3];
    }
    return cnd_combine(t) ? args[0x13] : args[0x14];
}
