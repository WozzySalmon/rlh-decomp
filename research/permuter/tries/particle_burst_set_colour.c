/* particle_burst_set_colour: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/particle_burst_set_colour.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void particle_burst_set_colour(int index, Vec4f *colour)
{
  int i;
  ParticleBurst *burst;
  ParticleBurst *b;
  if (((unsigned int) index) < 257)
  {
    burst = &particle_bursts[index];
    if ((burst->stamp != 0) && (burst->count > (i = 0)))
    {
      i = 0;
      b = burst;
      do
      {
        b = burst;
        b->particles[i].vec4 = *colour;
        i++;
      }
      while (i < b->count);
    }
  }
}
