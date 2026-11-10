/* footprint_set_quad: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/footprint_set_quad.c had 12 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void footprint_set_quad(FootprintVertex *vertex, FootprintColour colour, float u, float v, float x, float y, float z)
{
  int new_var3;
  unsigned char *c;
  FootprintVertex *new_var;
 do { c = &vertex->r; new_var3 = 0x20; c[0] = colour.r; c[1] = colour.g; c[2] = colour.b; c[3] = colour.a; *((float *) (((char *) vertex) + 0x1c)) = u; new_var = vertex; } while (0);
  *((float *) (((char *) new_var) + new_var3)) = v;
  {
    RwV3d position = {x, y, z};
    *((RwV3d *) vertex) = position;
  }
}
