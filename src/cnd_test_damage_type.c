/* cnd_test_damage_type 0x1c82c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * the damage-type condition, written straight-line as the original is (the words are unrolled and clear the terms
 * first). Six terms from cnd_eval_damage_type(actor, args[2 + 3i], args[3 + 3i]), the word args[4 + 3i] the
 * operator joining it to the next, combined by cnd_combine; returns args[0x13] if true, else args[0x14] (verified
 * from the words). The copy `arg` handed to cnd_combine is the original's own. `args` is the action record + 4. */
#include "script.h"
#include "system.h"

int cnd_test_damage_type(Actor *actor, int *args)
{
    CndTermsRaw arg;
    CndTermsRaw t;

    memset(&t, 0, sizeof(t));
    t.w[0] = cnd_eval_damage_type(actor, args[2], args[3]);
    t.w[1] = args[4];
    t.w[2] = cnd_eval_damage_type(actor, args[5], args[6]);
    t.w[3] = args[7];
    t.w[4] = cnd_eval_damage_type(actor, args[8], args[9]);
    t.w[5] = args[10];
    t.w[6] = cnd_eval_damage_type(actor, args[11], args[12]);
    t.w[7] = args[13];
    t.w[8] = cnd_eval_damage_type(actor, args[14], args[15]);
    t.w[9] = args[16];
    t.w[10] = cnd_eval_damage_type(actor, args[17], args[18]);
    arg = t;
    return cnd_combine(&arg) ? args[0x13] : args[0x14];
}
