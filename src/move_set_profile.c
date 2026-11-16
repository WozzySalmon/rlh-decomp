/* move_set_profile 0x126a00: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the statements
 * are in the original's order, the 100 is one local for both stores, the second profile has its own constants in a
 * block, and profile two's health store is written through move_profiles + 1).
 * Fills the two movement profiles (the ActorArmor templates at 0x2b5e30 and 0x2b5e70) at boot; a static initialiser
 * with no callers (verified). Each gets its health, walk and run steps, turn rate and the other numbers listed in
 * move_profile.h; the word at +0xc is the walk step unless 0.0 >= 1e-6 (verified: the original compares through the
 * soft-float routine, so the test is kept). */
#include "move_profile.h"

void move_set_profile(void)
{
    MoveProfile *p, *q;
    int hundred = 100;
    float walk = 0.044666667f;
    float zero = 0.0f;

    p = &move_profiles[0];
    move_profiles[0].max_health = hundred;
    p->armor = 0;
    p->run_step = 0.16733333f;
    p->walk_step = walk;
    p->field_18 = 0;
    p->field_1c = 0;
    p->turn_rate = 6.0f;
    p->field_14 = hundred;
    p->field_24 = 0;
    p->field_2c = 0;
    p->field_20 = 120.0f;
    p->field_28 = 1.0f;
    p->field_30 = 1.0f;
    p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    p->field_38 = 2.68f;
    p->field_3c = 10.04f;
    { /* a block of its own: the original loads the profile's two constants again (f20, f21) instead of reusing the first's */
    float walk2 = 0.044666667f;
    float zero2 = 0.0f;
    q = &move_profiles[1];
    (move_profiles + 1)->max_health = 1;
    q->armor = 0;
    q->walk_step = walk2;
    q->field_14 = 0;
    q->field_18 = 0;
    q->run_step = 0.249f;
    q->turn_rate = 6.0f;
    q->field_1c = 0;
    q->field_20 = zero2;
    q->field_24 = 0;
    q->field_2c = 0;
    q->field_28 = 1.0f;
    q->field_30 = 1.0f;
    q->walk_step_again = ((double)zero2 < 1e-6) ? walk2 : zero2;
    q->field_38 = 2.68f;
    q->field_3c = 14.94f;
    }
}
