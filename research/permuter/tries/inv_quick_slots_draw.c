/* inv_quick_slots_draw: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/inv_quick_slots_draw.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void inv_quick_slots_draw(MenuView *view)
{
  int i;
  int y;
  int dy;
  char **label;
  int *slots;
  unsigned char *pen;
  unsigned char *base;
  short *pen_y;
  int zero;
  font_current = 0;
  text_set_clip(10, 10, 438, 630);
  y = 0xac0000;
  base = (unsigned char *) menu_quick_slot_texts;
  do
  {
  }
  while (0);
  dy = -0x180000;
  label = quick_slot_empty_labels;
  slots = (int *) item_table;
  for (i = 0; i < 3; i++)
  {
    if (slots[80 + i] < 0)
    {
      text_from_fb_x(200, y >> 16);
      text_layout(*label, 0, 0, 0, 0, 1.2f);
    }
    label++;
 do { y += dy; } while (0);
  }

  ui_model_render(view, model_records[414].clump, 1);
  i = 0;
  if ((&menu_quick_slot_texts[0])->text == 0)
  {
    do
    {
      return;
    }
    while (0);
  }
  base = (unsigned char *) menu_quick_slot_texts;
  pen = base + 8;
  do
  {
    text_set_colour(text_colour_bright);
    pen_y = (short *) pen;
    if (i <= 0)
    {
      text_set_colour(text_colour_dim);
    }
    i++;
    text_from_fb_x(*((short *) (pen - 4)), *pen_y);
    zero = 0;
    text_layout(*((char **) (pen - 8)), zero, zero, zero, zero, 1.0f);
    pen += 12;
  }
  while ((*((char **) (pen - 8))) != 0);
}
