/* bodies_sweep_all: decomp-permuter's try (2026-11-13): 34 words differ from the original's, where src/bodies_sweep_all.c has 37.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void bodies_sweep_all(void)
{
  char *new_var;
  Body **p;
  new_var = (char *) (&body_pool);
  for (p = *((Body ***) (new_var + 0x18)); p <= ((*((Body ***) (((char *) (&body_pool)) + 0x18))) + ((*((int *) (((char *) (&body_pool)) + 0x20))) - 1)); p++)
  {
    Body *body = *p;
    if ((*p)->sweep_enabled)
    {
      body_sweep_world(body);
    }
  }

}
