/* fade_draw: decomp-permuter's try (2026-11-14): 19 words differ from the original's, where src/fade_draw.c has 30.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void fade_draw(void)
{
  ShadowQuadVertex v[4];
  int new_var;
  int new_var2;
  float rhw;
  float alpha;
  RwRenderStateSet(14, 0);
  fade_time_left -= 1.0f / 30.0f;
  rhw = 1.0f / ((RwCamera *) game_view)->near_plane;
  if (fade_time_left < 0.0f)
  {
    fade_time_left = 0.0f;
  }
  if (fade_out)
  {
    alpha = 255.0f - ((fade_time_left / fade_total) * 255.0f);
  }
  else
  {
    alpha = (fade_time_left / fade_total) * 255.0f;
  }
  v[0].position.z = RwIm2DGetNearScreenZ();
  v[1].position.z = RwIm2DGetNearScreenZ();
  v[2].position.z = RwIm2DGetNearScreenZ();
  new_var = 3;
  v[new_var].position.z = RwIm2DGetNearScreenZ();
  v[0].colour[0] = 0.0f;
  v[0].colour[1] = 0.0f;
  v[0].colour[2] = 0.0f;
  v[0].colour[new_var] = alpha;
  v[0].rhw = rhw;
  v[1].colour[0] = 0.0f;
  v[1].colour[1] = 0.0f;
  do
  {
    v[1].colour[2] = 0.0f;
    v[1].colour[3] = alpha;
    v[1].rhw = rhw;
    v[2].colour[0] = 0.0f;
    v[2].colour[1] = 0.0f;
    v[2].colour[2] = 0.0f;
    v[2].colour[3] = alpha;
    v[2].rhw = rhw;
    v[new_var].colour[0] = 0.0f;
    v[3].colour[1] = 0.0f;
    v[new_var].colour[2] = 0.0f;
  }
  while (0);
  v[3].colour[new_var] = alpha;
  v[3].rhw = rhw;
  v[0].position.x = 0.0f;
  v[0].position.y = 448.0f;
  v[0].colour[new_var] = alpha;
  v[1].position.x = 512.0f;
  new_var2 = 7;
  v[1].position.y = 448.0f;
  v[2].position.x = 512.0f;
  v[2].position.y = 0.0f;
  v[new_var].position.x = 0.0f;
  v[3].position.y = 0.0f;
  RwRenderStateSet(new_var2, 1);
  RwRenderStateSet(6, 0);
  RwRenderStateSet(8, 0);
  RwRenderStateSet(12, 1);
  RwRenderStateSet(1, 0);
  RwIm2DRenderPrimitive(5, v, 4);
  RwRenderStateSet(6, 1);
  RwRenderStateSet(8, 1);
}
