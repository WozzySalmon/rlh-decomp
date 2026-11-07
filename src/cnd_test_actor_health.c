/* cnd_test_actor_health 0x1c8680: the actor-health condition. Six terms from
 * cnd_eval_health(actor, args[2 + 3i], args[3 + 3i]), the words +4 of each
 * triple the operator joining it to the next, combined by cnd_combine;
 * returns args[0x13] if true, else args[0x14] (verified). `args` is the
 * action record + 4. */
#include "script.h"

int cnd_test_actor_health(Actor *actor, int *args)
{
    CndTermsRaw t;
    int i;

    for (i = 0; i < 6; i++) {
        t.w[i * 2] = cnd_eval_health(actor, args[2 + i * 3], args[3 + i * 3]);
        if (i < 5)
            t.w[i * 2 + 1] = args[4 + i * 3];
    }
    return cnd_combine(t) ? args[0x13] : args[0x14];
}
