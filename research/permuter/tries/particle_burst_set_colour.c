/* particle_burst_set_colour: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/particle_burst_set_colour.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
