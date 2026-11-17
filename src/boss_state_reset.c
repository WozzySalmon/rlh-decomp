/* boss_state_reset 0x10ff70: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the saved vectors'
 * stores in the original's order (5e's z first) and its two local-vector zero words as int stores (sw zero)).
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
    register int neg asm("$6");   /* nudge: the -1 constant in $6, as the original keeps it (no call here) */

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
    asm volatile("" ::: "memory");   /* nudge: the two -1 stores must follow every float store before them */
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
    asm volatile("" ::: "memory");   /* nudge: the original's last store sits after all these clears */
    boss5e_start_pos.y = zero;

    boss5e_owner = 0;
    boss_bfg_started = 0;
}
