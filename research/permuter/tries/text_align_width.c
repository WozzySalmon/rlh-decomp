/* text_align_width: decomp-permuter's try (2026-11-14): 17 words differ from the original's, where src/text_align_width.c has 31.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int text_align_width(TextPos pos, int mode)
{
  switch (mode)
  {
    case 0:
      return text_clip_right - pos.x;

    case 1:
      return pos.x - text_clip_left;

    case 2:
    {
      int left = (pos.x - text_clip_left) * 2;
      int right = (text_clip_right - pos.x) * 2;
      return (left < right) ? (left) : (right);
    }

  }

  return text_clip_right - text_clip_left;
}
