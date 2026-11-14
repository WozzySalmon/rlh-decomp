/* text_draw_aligned: decomp-permuter's try (2026-11-13): 43 words differ from the original's, where src/text_draw_aligned.c has 59.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void text_draw_aligned(char *text, void *raster, int mode)
{
  int advance = font_table[font_current].line_height - 5;
  int width = advance * strlen(text);
  switch (mode)
  {
    case 0:
      break;

    case 1:
      text_pen_x = text_pen_x - width;
      break;

    case 2:
      text_pen_x = text_pen_x - (width / 2);
      break;

    case 3:
      text++;
      text_pen_x = text_clip_left;
      break;

    case 4:
      text_pen_x = text_clip_left + (((text_clip_right - text_clip_left) - width) / 2);
      break;

    case 5:
      text_pen_x = text_clip_right - width;
      break;

  }

  while ((*text) && (text_pen_x < text_clip_right))
  {
    if (raster)
    {
      text_draw_glyph(*text, raster);
    }
    else
    {
      text_layout_lines(*text, 1, 1.0f);
    }
    text_pen_x += advance;
  }

  text_pen_y += font_table[font_current].line_height;
}
