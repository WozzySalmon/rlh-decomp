/* cnd_test_actor_health 0x1c8680: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since it is written unrolled with a zeroed local t and a separate copy u passed to cnd_combine).
 * The actor-health condition. Six terms from
 * cnd_eval_health(actor, args[2 + 3i], args[3 + 3i]), the words +4 of each
 * triple the operator joining it to the next, combined by cnd_combine;
 * returns args[0x13] if true, else args[0x14] (verified). `args` is the
 * action record + 4. */
#include "script.h"

int cnd_test_actor_health(Actor *actor, int *args)
{
    CndTermsRaw u;   /* the by-value copy cnd_combine takes (declared first: the original has it below t) */
    CndTermsRaw t = {{0}};

    t.w[0] = cnd_eval_health(actor, args[2], args[3]);
    t.w[1] = args[4];
    t.w[2] = cnd_eval_health(actor, args[5], args[6]);
    t.w[3] = args[7];
    t.w[4] = cnd_eval_health(actor, args[8], args[9]);
    t.w[5] = args[10];
    t.w[6] = cnd_eval_health(actor, args[11], args[12]);
    t.w[7] = args[13];
    t.w[8] = cnd_eval_health(actor, args[14], args[15]);
    t.w[9] = args[16];
    t.w[10] = cnd_eval_health(actor, args[17], args[18]);
    u = t;
    return cnd_combine(u) ? args[0x13] : args[0x14];
}
