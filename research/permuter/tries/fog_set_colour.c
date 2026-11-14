/* fog_set_colour: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/fog_set_colour.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void fog_set_colour(unsigned int packed)
{
  fog_colour[1] = packed >> 8;
  fog_colour[0] = packed;
  fog_colour[2] = packed >> 16;
}
