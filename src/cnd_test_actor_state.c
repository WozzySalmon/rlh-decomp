/* cnd_test_actor_state 0x1c88f8: the actor-state condition. Six terms from
 * cnd_eval_actor_state(actor, args[...], args[...]) (words +0x08/+0x0c,
 * +0x14/+0x18, ... stride 3, the third the operator), combined by
 * cnd_combine; returns +0x4c if true, else +0x50 (verified). `args` is
 * the action record + 4. */
#include "script.h"

int cnd_test_actor_state(Actor *actor, int *args)
{
    CndTermsRaw t;
    int i;

    for (i = 0; i < 6; i++) {
        t.w[i * 2] = cnd_eval_actor_state(actor, args[2 + i * 3], args[3 + i * 3]);
        if (i < 5)
            t.w[i * 2 + 1] = args[4 + i * 3];
    }
    return cnd_combine(t) ? args[0x13] : args[0x14];
}
