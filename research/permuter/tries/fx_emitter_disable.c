/* fx_emitter_disable: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/fx_emitter_disable.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void fx_emitter_disable(unsigned int index)
{
  if (index < 256)
  {
    (particle_bursts + index)->stamp = 0;
  }
}
