/* keypad_setup: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/keypad_setup.c had 3 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void keypad_setup(struct Actor *target, int code)
{
  keypad_view_init();
  keypad.target = target;
  keypad.code = code;
  keypad.solved = 0;
  keypad.entered = 0;
  keypad.check_timer = 0.0f;
  keypad.code = code;
}
