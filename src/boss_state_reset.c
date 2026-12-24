/* boss_state_reset 0x10ff70: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 50 words, original 50; the
 * tail's store order: ours emits boss5e_start_pos.y before the three saved-point floats and the two -1 stores
 * before the points; the original defers the y store to after boss5e_started, stores the points first, and zeros
 * boss57_weapon before boss57_state_flag).
 * The original reads the zero back from a stack vector it set to 0,0,0 (a local the compiler keeps).
 * Writing the chained -1 assignment before the vector stores gives the original's address registers and -1 register;
 * after them it moved all four table bases and the constant (verified from the compiled words). The earlier pin and
 * two empty asms are gone under the owner's 2026-11-19 rule.
 * Clears the boss globals (timers, phase and target handles, saved vectors, weapon actor handles) when a level resets
 * (verified). */
#include "creature_update.h"

OWN(0x40f590, float boss58_point_x);
OWN(0x40f594, float boss58_point_y);
OWN(0x40f598, float boss58_point_z);
OWN(0x40f564, int boss_ambush_group);
OWN(0x40f560, int boss57_last_stage);
OWN(0x40f568, Actor *boss_ambush_actor);
OWN(0x40f59c, Actor *boss58_weapon);
OWN(0x40f5a0, int boss58_shots);
OWN(0x40f570, void *boss5a_egg_sack);
OWN(0x40f5ac, int boss_bfg_started);

void boss_state_reset(void)
{
    RwV3d zero_vec;
    float zero;

    zero_vec.x = 0.0f;
    zero_vec.y = 0.0f;
    zero_vec.z = 0.0f;
    zero = zero_vec.x;

    boss57_last_stage = boss_ambush_group = -1;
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
    boss5e_start_pos.y = zero;
    boss5e_start_pos.z = zero;
    boss58_point_x = zero;
    boss58_point_y = zero;
    boss58_point_z = zero;
    boss5c_timer = zero;
    boss_ambush_actor = 0;
    boss57_state_flag = 0;
    boss57_weapon = 0;
    boss58_weapon = 0;
    boss5a_flag = 0;
    boss58_shots = 0;
    boss5e_started = 0;
    boss5a_egg_sack = 0;
    boss5e_owner = 0;
    boss_bfg_started = 0;
}
