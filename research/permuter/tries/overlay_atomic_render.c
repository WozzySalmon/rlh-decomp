/* overlay_atomic_render: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/overlay_atomic_render.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
