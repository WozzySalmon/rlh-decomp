/* overlay_atomic_render: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/overlay_atomic_render.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int overlay_atomic_render(RpAtomic *atomic, OverlayFlashes *source)
{
  void *saved = atomic->pipeline;
  overlay_source = source;
  atomic->pipeline = overlay_pipeline;
  RwRenderStateSet(20, 1);
  atomic->render(atomic);
  atomic->pipeline = saved;
  return 0;
}
