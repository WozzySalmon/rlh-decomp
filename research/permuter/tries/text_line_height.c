/* text_line_height: decomp-permuter's try (2026-11-14): 9 words differ from the original's, where src/text_line_height.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int text_line_height(void)
{
  unsigned char new_var2;
  unsigned char *new_var;
  new_var2 = (new_var2 = (&font_table[*new_var])->line_height);
  new_var = &font_current;
  return (new_var2 + 1) & 0xff;
}
