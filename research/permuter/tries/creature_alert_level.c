/* creature_alert_level: decomp-permuter's try (2026-11-14): 21 words differ from the original's, where src/creature_alert_level.c has 23.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
float creature_alert_level(Creature *creature)
{
  int state;
  int clip;
  if ((*creature).state >= 0)
  {
    clip = creature->anim->clip;
    if ((clip != 0x2a) && (clip != 0x56))
    {
      if ((creature->state & 0x40000000) || (clip == 0x29))
      {
        return 1.0f;
        return 0.0f;
      }
    }
  }
  return 2.0f;
}
