/* boss_state_reset: decomp-permuter's try (2026-11-13): 10 words differ from the original's, where src/boss_state_reset.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void boss_state_reset(void)
{
  RwV3d zero_vec;
  float zero;
  zero_vec.x = 0.0f;
  zero_vec.y = 0.0f;
  zero_vec.z = 0.0f;
  zero = zero_vec.x;
  boss57_last_stage = (boss_ambush_group = -1);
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
  boss58_point_y = zero;
  boss5e_start_pos.y = zero;
  boss5e_start_pos.z = zero;
  boss58_point_x = zero;
  boss58_point_z = zero;
  boss5c_timer = zero;
  boss_ambush_actor = 0;
  boss57_state_flag = 0;
  boss57_weapon = 0;
  boss58_weapon = 0;
  boss5a_flag = 0;
  boss58_shots = 0;
  boss5e_started = 0;
  boss5a_counter = 0;
  boss5e_owner = 0;
  boss_bfg_started = 0;
}
