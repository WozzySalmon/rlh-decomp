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
    p->alarm_radius = 0;
    p->far_range = 0;
    p->turn_rate = 6.0f;
    p->near_range = hundred;
    p->reaction_rate_frames = 0;
    p->reaction_slide_frames = 0;
    p->view_angle = 120.0f;
    p->reaction_rate = 1.0f;
    p->knockback_scale = 1.0f;
    p->walk_step_again = ((double)zero < 1e-6) ? walk : zero;
    p->walk_arc = 2.68f;
    p->run_arc = 10.04f;
    { /* a block of its own: the original loads the profile's two constants again (f20, f21) instead of reusing the first's */
    float walk2 = 0.044666667f;
    float zero2 = 0.0f;
    q = &move_profiles[1];
    (move_profiles + 1)->max_health = 1;
    q->armor = 0;
    q->walk_step = walk2;
    q->near_range = 0;
    q->alarm_radius = 0;
    q->run_step = 0.249f;
    q->turn_rate = 6.0f;
    q->far_range = 0;
    q->view_angle = zero2;
    q->reaction_rate_frames = 0;
    q->reaction_slide_frames = 0;
    q->reaction_rate = 1.0f;
    q->knockback_scale = 1.0f;
    q->walk_step_again = ((double)zero2 < 1e-6) ? walk2 : zero2;
    q->walk_arc = 2.68f;
    q->run_arc = 14.94f;
    }
}
