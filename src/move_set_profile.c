/* move_set_profile 0x126a00: UNCHECKED (match_check.py: NO MATCH, 109 words differ, ours 106 words, original 113; the soft-double compare against 1e-6 loads its constant differently (the `li.d` -> `dli` assembler difference, 5 words twice) and the scheduler orders the two profiles' stores differently).
 * Fills the two movement profiles (the ActorArmor templates at 0x2b5e30 and 0x2b5e70) at boot; a static initialiser
 * with no callers (verified). Each gets its health, walk and run steps, turn rate and the other numbers listed in
 * move_profile.h; the word at +0xc is the walk step unless 0.0 >= 1e-6 (verified: the original compares through the
 * soft-float routine, so the test is kept). */
#include "move_profile.h"

void move_set_profile(void)
{
    MoveProfile *p0 = &move_profiles[0];
    MoveProfile *p = p0;
    {
        float zero = 0.0f;
        float walk = 0.044666667f;

        p->max_health = 100;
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
    }
    p = &move_profiles[1];
    {
        float zero = 0.0f;
        float walk = 0.044666667f;

        p0->field_38 = 2.68f;
        p0->field_3c = 10.04f;

        p->max_health = 1;
        p->run_step = 0.249f;
        p->turn_rate = 6.0f;
        p->field_14 = 0;
        p->field_18 = 0;
        p->field_1c = 0;
        p->field_20 = zero;
        p->field_30 = 1.0f;
        p->armor = 0;
        p->walk_step = walk;
        p->field_24 = 0;
        p->field_2c = 0;
        p->field_28 = 1.0f;
        p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    }
    p->field_38 = 2.68f;
    p->field_3c = 14.94f;
}
