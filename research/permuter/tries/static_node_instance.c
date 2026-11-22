/* static_node_instance: decomp-permuter's try (2026-11-22): 5 words differ from the original's, where src/static_bridge.c has 18.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int static_node_instance(void *instance, float **out_array)
{
  unsigned int i = 0;
  unsigned int count;
  float *base;
  float *p4;
  float *p12;
  count = *((unsigned int *) (((ModelInstance *) instance)->mesh_record + 4));
  base = *out_array;
  if (count == 0)
  {
    goto out;
  }
  p12 = base;
  p12 = p12 + 3;
  p4 = base + 1;
  do
  {
    p12[-3] = static_overlay_a.x;
    base += 4;
    i++;
    p4[0] = ((float *) (&static_overlay_a))[1];
    p4[1] = ((float *) (&static_overlay_b))[1];
    p4 = base + 1;
    p12[0] = ((float *) (&static_overlay_b))[1];
    p12 += 4;
  }
  while (i < count);
  out:
  return 1;

}
