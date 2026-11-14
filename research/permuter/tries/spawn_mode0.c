/* spawn_mode0: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/spawn_mode0.c has 32.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
Actor *spawn_mode0(Actor *spawner)
{
  int *new_var;
  SpawnerData *d = (SpawnerData *) (((char *) spawner) + 0x168);
  Actor *spawned = 0;
  int i;
  new_var = d->template_decl;
  if ((d->delay != 0.0f) && (d->countdown != 0.0f))
  {
    return 0;
  }
  for (i = 0; i < 4; i++)
  {
    if (new_var[i] != (-1))
    {
      spawned = spawn_copy(spawner, i);
    }
  }

  d->countdown = d->delay;
  return spawned;
}
