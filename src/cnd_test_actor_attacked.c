/* cnd_test_actor_attacked 0x1c87c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * the actor-attacked condition, written straight-line as the original is (the words are unrolled and clear the
 * terms first). Six terms from cnd_eval_attacked(actor, attacker), the attacker an actor argument at args[3 + 2i];
 * the word args[4 + 2i] is the operator joining it to the next, combined by cnd_combine; returns args[0xe] if
 * true, else args[0xf] (verified from the words). `args` is the action record + 4. */
#include "script.h"
#include "system.h"

int cnd_test_actor_attacked(Actor *actor, int *args)
{
    CndTermsRaw arg;
    CndTermsRaw t;

    memset(&t, 0, sizeof(t));
    t.w[0] = cnd_eval_attacked(actor, (Actor *)args[3]);
    t.w[1] = args[4];
    t.w[2] = cnd_eval_attacked(actor, (Actor *)args[5]);
    t.w[3] = args[6];
    t.w[4] = cnd_eval_attacked(actor, (Actor *)args[7]);
    t.w[5] = args[8];
    t.w[6] = cnd_eval_attacked(actor, (Actor *)args[9]);
    t.w[7] = args[10];
    t.w[8] = cnd_eval_attacked(actor, (Actor *)args[11]);
    t.w[9] = args[12];
    t.w[10] = cnd_eval_attacked(actor, (Actor *)args[13]);
    arg = t;
    return cnd_combine(&arg) ? args[14] : args[15];
}
