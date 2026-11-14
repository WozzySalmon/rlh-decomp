/* keypad_view_init: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/keypad_view_init.c had 3 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
