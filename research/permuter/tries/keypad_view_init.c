/* keypad_view_init: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/keypad_view_init.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void keypad_view_init(void)
{
  float new_var;
  new_var = 1.0f;
  keypad.matrix.at.z = new_var;
  new_var = 0.44f;
  keypad.matrix.pos.z = -new_var;
  keypad.matrix.up.y = 1.0f;
  keypad.matrix.right.x = 1.0f;
}
