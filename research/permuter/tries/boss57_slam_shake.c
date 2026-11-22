/* boss57_slam_shake: decomp-permuter's try (2026-11-22): 20 words differ from the original's, where src/boss57_slam_shake.c has 33.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void boss57_slam_shake(Actor *boss, RwV3d *slam, RwV3d *target_pos, float radius, float damage, float shake, float falloff)
{
  {
    RwV3d a;
    RwV3d b;
    a.x = slam->x;
    a.y = slam->y;
    a.z = slam->z;
    b.x = target_pos->x;
    b.y = target_pos->y;
    b.z = target_pos->z;
    if (slam_distance(&a, &b) < radius)
    {
      CreatureHit *hit = (CreatureHit *) (&a);
      hit->type = 12;
      hit->joint = 0;
      hit->damage = (int) (damage + 0.5f);
      actor_send_message(controlled_actor, boss, 0x0a, (int) hit, 0);
    }
  }
  {
    RwV3d delta;
    RwV3d eye;
    float amount;
    float fo;
    float one;
    float dx2;
    camera_eye_position(&eye, &game_camera);
    delta.x = slam->x - eye.x;
    delta.y = slam->y - eye.y;
    delta.z = slam->z - eye.z;
    fo = falloff * falloff;
    one = 1.0f;
    dx2 = delta.x * delta.x;
    fo = (dx2 + (delta.z * delta.z)) / fo;
    fo = one - fo;
    amount = shake * fo;
    if (amount > 0.0f)
    {
      camera_shake(&game_camera, amount, 0.1f, 0.5f, 1.5000001f);
    }
  }
}
