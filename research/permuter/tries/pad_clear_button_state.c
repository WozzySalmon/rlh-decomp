/* pad_clear_button_state: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/pad_clear_button_state.c had 6 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void pad_clear_button_state(int port)
{
  PadPort *p = &pad_ports[port];
  p->word_114 = 0xffff;
  p->word_10c = 0;
 do { p->buttons_prev = 0xffff; p->buttons = 0; p->word_110 = 0; } while (0);
  p->word_108 = 0;
}
