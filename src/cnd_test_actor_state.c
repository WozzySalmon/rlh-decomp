/* cnd_test_actor_state 0x1c88f8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since it is written unrolled with a zeroed local t and a separate copy u passed to cnd_combine).
 * The actor-state condition. Six terms from
 * cnd_eval_actor_state(actor, args[...], args[...]) (words +0x08/+0x0c,
 * +0x14/+0x18, ... stride 3, the third the operator), combined by
 * cnd_combine; returns +0x4c if true, else +0x50 (verified). `args` is
 * the action record + 4. */
#include "script.h"

int cnd_test_actor_state(Actor *actor, int *args)
{
    CndTermsRaw u;   /* the by-value copy cnd_combine takes (declared first: the original has it below t) */
    CndTermsRaw t = {{0}};

    t.w[0] = cnd_eval_actor_state(actor, args[2], args[3]);
    t.w[1] = args[4];
    t.w[2] = cnd_eval_actor_state(actor, args[5], args[6]);
    t.w[3] = args[7];
    t.w[4] = cnd_eval_actor_state(actor, args[8], args[9]);
    t.w[5] = args[10];
    t.w[6] = cnd_eval_actor_state(actor, args[11], args[12]);
    t.w[7] = args[13];
    t.w[8] = cnd_eval_actor_state(actor, args[14], args[15]);
    t.w[9] = args[16];
    t.w[10] = cnd_eval_actor_state(actor, args[17], args[18]);
    u = t;
    return cnd_combine(u) ? args[0x13] : args[0x14];
}
