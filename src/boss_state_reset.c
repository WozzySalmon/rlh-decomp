/* boss_state_reset 0x10ff70: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since every vector is
 * copied field by field from a zero one, and boss 5e's start point is cleared after its started flag).
 * Clears the boss globals (timers, phase and target handles, saved vectors, weapon actor handles) when a level
 * resets (verified). */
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
    RwV3d zero;

    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    boss_ambush_group = boss57_last_stage = -1;
    boss57_clip146_offset.x = zero.x;
    boss57_clip146_offset.y = zero.y;
    boss57_clip146_offset.z = zero.z;
    boss57_clip148_offset.x = zero.x;
    boss57_clip148_offset.y = zero.y;
    boss57_clip148_offset.z = zero.z;
    boss_reset_point.x = zero.x;
    boss_reset_point.y = zero.y;
    boss_reset_point.z = zero.z;
    boss58_point_x = zero.x;
    boss58_point_y = zero.y;
    boss58_point_z = zero.z;
    boss_ambush_actor = 0;
    boss57_weapon = 0;
    boss57_state_flag = 0;
    boss58_weapon = 0;
    boss58_shots = 0;
    boss5a_flag = 0;
    boss5a_egg_sack = 0;
    boss5e_started = 0;
    boss5e_start_pos.x = zero.x;
    boss5e_start_pos.y = zero.y;
    boss5e_start_pos.z = zero.z;
    boss5c_timer = 0.0f;
    boss5e_owner = 0;
    boss_bfg_started = 0;
}
