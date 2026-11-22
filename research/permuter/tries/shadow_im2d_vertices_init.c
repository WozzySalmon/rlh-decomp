/* shadow_im2d_vertices_init: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/shadow_im2d_vertices_init.c had 6 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void shadow_im2d_vertices_init(void)
{
  int i;
  BorderTemplateVertex *v;
  shadow_pipeline_create();
  v = (BorderTemplateVertex *) shadow_border_vertices;
  for (i = 0; i < 5; i++)
  {
    v[i].r = 255.0f;
    v[i].g = 255.0f;
 do { v[i].b = 255.0f; v[i].w = 0; } while (0);
    *((int *) (&v[i].x)) = 0;
    *((int *) (&v[i].y)) = 0;
  }

  v = ((BorderTemplateVertex *) shadow_border_vertices) + 1;
  v[0].x = 63.0f;
  v[1].x = 63.0f;
  v[1].y = 63.0f;
  v[2].y = 63.0f;
}
