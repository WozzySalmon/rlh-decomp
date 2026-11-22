/* text_set_clip: decomp-permuter's try (2026-11-22): 12 words differ from the original's, where src/text_set_clip.c has 17.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void text_set_clip(int top, int left, int bottom, int right)
{
  TextClipState *new_var;
  ((TextClipState *) (&text_clip_top))->top = top;
  ((TextClipState *) (&text_clip_top))->bottom = bottom;
  new_var->left = (short) (((float) ((short) left)) * 0.8f);
 new_var->right = (short) (((float) ((short) right)) * 0.8f); new_var = (TextClipState *) (&text_clip_saved_top); *new_var = *((TextClipState *) (&text_clip_top));
}
