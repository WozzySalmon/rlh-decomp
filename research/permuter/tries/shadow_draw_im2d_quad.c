/* shadow_draw_im2d_quad: decomp-permuter's try (2026-11-16): 51 words differ from the original's, where src/shadow_draw_im2d_quad.c has 55.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int shadow_draw_im2d_quad(float x0, float y0, float x1, float y1, float z, float rhw, float uv)
{
  int new_var;
  ShadowQuadVertex v[4];
  int i;
  v[0].position.x = x0;
  v[0].position.y = y0;
  v[0].position.z = z;
 do { v[0].u = uv; do { v[0].v = uv; v[1].position.x = x0; v[1].position.y = y1; v[1].position.z = z; v[1].u = uv; v[1].v = uv + 1.0f; v[2].position.x = x1; v[2].position.y = y0; v[2].position.z = z; new_var = 0; v[2].u = uv + 1.0f; v[2].v = uv; } while (0); } while (0);
  v[3].position.x = x1;
  v[3].position.y = y1;
  v[3].position.z = z;
  v[3].u = uv + 1.0f;
  v[3].v = uv + 1.0f;
  for (i = new_var; i < 4; i++)
  {
    v[i].rhw = rhw;
    v[i].colour[0] = 255.0f;
    v[i].colour[1] = 255.0f;
    v[i].colour[2] = 255.0f;
    v[i].colour[3] = (i = 255.0f);
  }

  RwIm2DRenderPrimitive(4, v, 4);
  return 1;
}
