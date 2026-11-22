/* static_overlay_draw: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/static_overlay_draw.c had 16 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int static_overlay_draw(RwV2d *a, RwV2d *b, int c, float alpha, int d)
{
  int saved[7];
  int tl_clipper;
  PipelineStash *stash;
  alpha = alpha * 128.1f;
  static_overlay_a = *a;
  static_overlay_b = *b;
  static_overlay_alpha = (int) alpha;
  static_overlay_c = c;
  static_overlay_d = d;
  if (static_overlay_pipeline == 0)
  {
    return 1;
  }
  do
  {
    static_overlay_matrix.right.x = (static_overlay_matrix.up.y = (static_overlay_matrix.at.z = 1.0f));
    static_overlay_matrix.pos.x = (static_overlay_matrix.pos.y = (static_overlay_matrix.pos.z = (static_overlay_matrix.up.z = (static_overlay_matrix.at.x = (static_overlay_matrix.at.y = (static_overlay_matrix.right.y = (static_overlay_matrix.right.z = (static_overlay_matrix.up.x = 0.0f))))))));
    static_overlay_matrix.flags |= 0x20003;
 do { RwRenderStateGet(6, &saved[0]); RwRenderStateGet(8, &saved[1]); RwRenderStateGet(20, &saved[2]); RwRenderStateGet(10, &saved[3]); RwRenderStateGet(11, &saved[4]); RwRenderStateGet(12, &saved[5]); RwRenderStateGet(9, &saved[6]); RwRenderStateSet(6, 0); } while (0);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(10, 5);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(12, 1);
    RwRenderStateSet(9, 2);
    tl_clipper = rwsky_get_true_tl_clipper();
    stash = rw_im3d_get_stash();
    stash->matrix = &static_overlay_matrix;
    stash->vertices = 0;
    stash->unknown_0c = 0;
    stash->unknown_34 = 0;
    stash->pipeline = static_overlay_pipeline;
    stash->primitive = 6;
    stash->stride = 1;
    stash->count = 1;
    stash->count_38 = 1;
    stash->index_count = 1;
    rwsky_select_true_tl_clipper(0);
    RxPipelineExecute(static_overlay_pipeline, &stash->unknown_0c, 1);
    rwsky_select_true_tl_clipper(tl_clipper);
    RwRenderStateSet(6, saved[0]);
    RwRenderStateSet(8, saved[1]);
    RwRenderStateSet(20, saved[2]);
    RwRenderStateSet(10, saved[3]);
    RwRenderStateSet(11, saved[4]);
    RwRenderStateSet(12, saved[5]);
    RwRenderStateSet(9, saved[6]);
    return 0;
  }
  while (0);
  return 0;
}
