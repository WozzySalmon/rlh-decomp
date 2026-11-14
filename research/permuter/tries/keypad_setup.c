/* keypad_setup: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/keypad_setup.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void keypad_setup(struct Actor *target, int code)
{
  keypad_view_init();
  keypad.target = target;
  keypad.solved = 0;
  keypad.entered = 0;
  keypad.check_timer = 0.0f;
  keypad.code = code;
}
