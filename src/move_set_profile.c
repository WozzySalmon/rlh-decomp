/* move_set_profile 0x126a00: UNCHECKED (match_check.py: NO MATCH, 106 words differ, ours 112 words, original 113; the two profiles' bases go to the original's registers (first s1, second s0) and the 1e-6 test matches; left: the two 100 constants share one register in the original, the float registers f0-f2 load in another order, and the stores around each profile's test land in another order).
 * Fills the two movement profiles (the ActorArmor templates at 0x2b5e30 and 0x2b5e70) at boot; a static initialiser
 * with no callers (verified). Each gets its health, walk and run steps, turn rate and the other numbers listed in
 * move_profile.h; the word at +0xc is the walk step unless 0.0 >= 1e-6 (verified: the original compares through the
 * soft-float routine, so the test is kept). */
#include "move_profile.h"

void move_set_profile(void)
{
    MoveProfile *p, *q;
    float zero = 0.0f;
    float walk = 0.044666667f;

    move_profiles[0].max_health = 100;
    p = &move_profiles[0];
    p->run_step = 0.16733333f;
    p->turn_rate = 6.0f;
    p->field_14 = 100;
    p->field_20 = 120.0f;
    p->field_30 = 1.0f;
    p->armor = 0;
    p->walk_step = walk;
    p->field_18 = 0;
    p->field_1c = 0;
    p->field_24 = 0;
    p->field_2c = 0;
    p->field_28 = 1.0f;
    p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    p->field_38 = 2.68f;
    p->field_3c = 10.04f;

    q = &move_profiles[1];
    move_profiles[1].max_health = 1;
    q->run_step = 0.249f;
    q->turn_rate = 6.0f;
    q->field_30 = 1.0f;
    q->armor = 0;
    q->walk_step = walk;
    q->field_14 = 0;
    q->field_18 = 0;
    q->field_1c = 0;
    q->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    q->field_20 = zero;
    q->field_24 = 0;
    q->field_2c = 0;
    q->field_28 = 1.0f;
    q->field_38 = 2.68f;
    q->field_3c = 14.94f;
}
