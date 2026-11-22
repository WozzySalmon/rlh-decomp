/* player_scope_camera_end: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/player_scope_camera_end.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void player_scope_camera_end(void)
{
  RwV3d forward;
  RwV3d up;
  RwV3d pos;
  RwV3d fwd;
  RwV3d upv;
  float new_var;
  RwV3d *at;
  float one;
  if (scope_view_active)
  {
    camera_place_at_point(&game_camera, &scope_saved_eye);
    matrix_copy(game_camera.view, scope_saved_view);
    camera_set_view_window(&game_camera, 0, default_view_window, default_view_window, 1.4285715f);
    scope_camera_restored = 1;
    forward.x = scope_forward[0];
    new_var = 1.0f;
    forward.y = scope_forward[1];
    forward.z = scope_forward[2];
    scope_view_active = 0;
    player_scope_view_flag = 0;
    up.x = 0.0f;
    one = new_var;
    up.y = one;
    up.z = 0.0f;
    *((int *) (&forward.y)) = 0;
    at = (controlled_actor->attach) ? (actor_target_position(controlled_actor->attach)) : (&controlled_actor->pos);
    pos.x = at->x;
    pos.y = at->y;
    pos.z = at->z;
    fwd.x = forward.x;
    fwd.y = forward.y;
    fwd.z = forward.z;
    upv.x = up.x;
    upv.y = up.y;
    upv.z = up.z;
    actor_place_oriented(controlled_actor, &pos, &fwd, &upv);
    if (player_scope_view_flag == 0)
    {
      light_clear_shot_flag();
      set_ambient_colour(1, new_var, 1.0f, new_var);
    }
  }
  else
    if (player_scope_pending_end)
  {
    camera_place_at_point(&game_camera, &scope_saved_eye);
    matrix_copy(game_camera.view, scope_saved_view);
    camera_set_view_window(&game_camera, 0, default_view_window, default_view_window, 1.4285715f);
    player_scope_pending_end = 0;
    scope_camera_restored = 1;
  }
}
