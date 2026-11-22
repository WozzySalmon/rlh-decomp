/* goal_list_draw: decomp-permuter's try (2026-11-22): 3 words differ from the original's, where src/goal_list_draw.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void goal_list_draw(void)
{
  int i;
  unsigned char *colour;
  unsigned char *open_colour = goal_colour_open;
  text_set_clip(60, 175, 300, 595);
  text_from_fb_x(175, 60);
  for (i = journal_goals_first_row; i < 30; i++)
  {
    int shift = i * 2;
    int word = journal_goals[i / 16];
    if ((word >> shift) & 1)
    {
      word = shift;
      colour = goal_colour_done;
      if (((journal_goals[i / 16] >> (word + 1)) & 1) == 0)
      {
        colour = open_colour;
      }
      text_set_colour(colour);
      text_layout(string_lookup(goal_text_tables[game_state_table[game_state].journal_chapter], i), 0, 3, 1, 0, 1.0f);
    }
  }

}
