/* boss_state_reset 0x10ff70: UNCHECKED (match_check.py: NO MATCH, 40 words differ, ours 50 words, original 50; the
 * table addresses are built in another order and other registers, and the -1 stores and the last store are
 * scheduled among the float clears; 2026-11-20: was a forced match, its register pin and two empty asms dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: the saved vectors' stores in the original's order
 * (5e's z first) and its two local-vector zero words as int stores (sw zero).
 * Clears the boss globals on a level reset: the timer, the phase and target handles, the four saved vectors
 * (clip146_offset, clip148_offset, reset_point, 5e_start_pos) and the weapon actor handles, then reads its zero back
 * out of a stack vector it set to 0,0,0, which the original keeps (verified in the original's code). */
#include "creature_update.h"

OWN(0x40f590, float boss58_point_x);
OWN(0x40f594, float boss58_point_y);
OWN(0x40f598, float boss58_point_z);
OWN(0x40f564, int boss_ambush_group);
OWN(0x40f560, int boss57_last_stage);
OWN(0x40f568, Actor *boss_ambush_actor);
OWN(0x40f59c, Actor *boss58_weapon);
OWN(0x40f5a0, int boss58_shots);
OWN(0x40f570, int boss5a_counter);
OWN(0x40f5ac, int boss_bfg_started);

void boss_state_reset(void)
{
    RwV3d zero_vec;
    float zero;
    int neg;

    zero_vec.x = 0.0f;
    zero = zero_vec.x;
    neg = -1;
    /* The stores go in the original's order: its first wave is the x and z of the four saved vectors in the order
     * 146, 148, reset, 5e, with boss5e_start_pos.z written before its record's x; the second wave is the timer, the
     * two zero words of the local vector, then the y of the four saved vectors one at a time, with 5e's last. */
    boss5e_start_pos.z = zero;
    boss5c_timer = zero;
    /* the original folds these two to `sw zero`, not to a store of the zero it read from the vector */
    *(int *)&zero_vec.y = 0;
    *(int *)&zero_vec.z = 0;
    boss57_clip146_offset.x = zero;
    boss57_clip146_offset.y = zero;
    boss57_clip146_offset.z = zero;
    boss57_clip148_offset.x = zero;
    boss57_clip148_offset.y = zero;
    boss57_clip148_offset.z = zero;
    boss_reset_point.x = zero;
    boss_reset_point.y = zero;
    boss_reset_point.z = zero;
    boss5e_start_pos.x = zero;
    boss58_point_x = zero;
    boss58_point_y = zero;
    boss58_point_z = zero;
    boss57_last_stage = neg;
    boss_ambush_group = neg;
    boss_ambush_actor = 0;
    boss57_weapon = 0;
    boss57_state_flag = 0;
    boss58_weapon = 0;
    boss58_shots = 0;
    boss5a_flag = 0;
    boss5a_counter = 0;
    boss5e_started = 0;
    boss5e_start_pos.y = zero;

    boss5e_owner = 0;
    boss_bfg_started = 0;
}
