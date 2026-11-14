/* text_draw_run: decomp-permuter's try (2026-11-13): 1 words differ from the original's, where src/text_draw_run.c has 50.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void text_draw_run(char *text, char *end, void *raster, int width, int mode, TextPen pen, float scale)
{
  char new_var;
  char *p;
  switch (mode)
  {
    case 0:
      text_pen_x = pen.x;
      break;

    case 1:
      text_pen_x = pen.x - width;
      break;

    case 2:
      text_pen_x = pen.x - (width / 2);
      break;

    case 3:
      text_pen_x = text_clip_left;
      break;

    case 4:
      text_pen_x = text_clip_left + (((text_clip_right - text_clip_left) - width) / 2);
      break;

    case 5:
      text_pen_x = text_clip_right - width;
      break;

  }

  for (p = text; p < end; p++)
  {
    if (raster)
    {
      text_draw_glyph(new_var = *p, raster);
    }
    else
    {
      text_layout_lines(*p, 1, scale);
    }
  }

}
