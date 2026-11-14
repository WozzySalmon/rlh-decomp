/* fog_set_colour: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/fog_set_colour.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void fog_set_colour(unsigned int packed)
{
  fog_colour[1] = packed >> 8;
  fog_colour[0] = packed;
  fog_colour[2] = packed >> 16;
}
