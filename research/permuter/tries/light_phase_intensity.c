/* light_phase_intensity: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/light_phase_intensity.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float light_phase_intensity(Actor *actor, float seconds)
{
  LightData *d = (LightData *) (((char *) actor) + 0x168);
  switch (d->anim)
  {
    case 1:
      if (seconds != 0.0f)
    {
      return (d->intensity * d->phase_time) / seconds;
    }

    case 2:
      return d->intensity;

    case 3:
      if (seconds != 0.0f)
    {
      float gone = seconds - d->phase_time;
      float level = gone * d->intensity;
      seconds = level;
      return seconds / seconds;
    }

    default:
      return 0.0f;

  }

}
