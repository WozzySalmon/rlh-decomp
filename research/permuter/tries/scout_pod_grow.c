/* scout_pod_grow: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/scout_pod_grow.c had 11 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
