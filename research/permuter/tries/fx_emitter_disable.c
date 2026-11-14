/* fx_emitter_disable: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/fx_emitter_disable.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void fx_emitter_disable(unsigned int index)
{
  if (index < 256)
  {
    (particle_bursts + index)->stamp = 0;
  }
}
