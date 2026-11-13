/* cnd_test_item_in_hand 0x1c8538: byte for byte the original's (match_check.py: MATCH, 2026-11-12, straight-line as the original is: memset the terms, the six terms unrolled, and the copy through the by-value argument left to the source (cnd_test_actor_attacked's shape)).
 * The item-in-hand condition. Six terms
 * from cnd_eval_item_in_hand(actor, args[...], args[...]) (words +0x08/+0x0c,
 * +0x14/+0x18, ... stride 3, the third the operator), combined by
 * cnd_combine; returns +0x4c if true, else +0x50 (verified). `args` is
 * the action record + 4. */
#include "script.h"
#include "system.h"

int cnd_test_item_in_hand(Actor *actor, int *args)
{
    CndTermsRaw arg;
    CndTermsRaw t;

    memset(&t, 0, sizeof(t));
    t.w[0] = cnd_eval_item_in_hand(actor, args[2], args[3]);
    t.w[1] = args[4];
    t.w[2] = cnd_eval_item_in_hand(actor, args[5], args[6]);
    t.w[3] = args[7];
    t.w[4] = cnd_eval_item_in_hand(actor, args[8], args[9]);
    t.w[5] = args[10];
    t.w[6] = cnd_eval_item_in_hand(actor, args[11], args[12]);
    t.w[7] = args[13];
    t.w[8] = cnd_eval_item_in_hand(actor, args[14], args[15]);
    t.w[9] = args[16];
    t.w[10] = cnd_eval_item_in_hand(actor, args[17], args[18]);
    arg = t;
    return cnd_combine(arg) ? args[0x13] : args[0x14];
}
