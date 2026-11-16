/* scout_pod_grow: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/scout_pod_grow.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void scout_pod_grow(Actor *spawner, Creature *pod, float *age, float host_scale)
{
  float frac = 1.0f;
  ModelRecord *new_var;
  float grow;
  *age += 0.033333335f;
  grow = ((ScoutSpawnerData *) (((char *) spawner) + 0x168))->grow_time;
  if (!(grow < (*age)))
  {
    frac = (*age) / grow;
  }
  pod->model_scale = ((new_var = model_records)[pod->anim->group].scale / host_scale) * frac;
}
