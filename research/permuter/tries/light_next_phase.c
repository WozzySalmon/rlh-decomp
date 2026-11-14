/* light_next_phase: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/light_next_phase.c has 27.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int light_next_phase(Actor *actor)
{
  LightData *d = (LightData *) (((char *) actor) + 0x168);
  int phase = 0;
  int new_var;
  new_var = d->anim;
  while (phase != new_var)
  {
    if (phase == 0)
    {
      phase = new_var;
    }
    if (phase == 1)
    {
      phase = 2;
    }
    else
      if (phase == 2)
    {
      phase = 3;
    }
    else
      if (phase == 3)
    {
      phase = 4;
    }
    else
    {
      phase = 1;
    }
    if (light_phase_duration(phase, d) != 0.0f)
    {
      break;
    }
  }

  return phase;
}
