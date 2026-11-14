/* pad_clear_analog_state: decomp-permuter's try (2026-11-13): 21 words differ from the original's, where src/pad_clear_analog_state.c has 24.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void pad_clear_analog_state(int port)
{
  PadPort *p = &pad_ports[port];
  int i;
  unsigned long long new_var;
  for (i = 0; i < 16; i++)
  {
    new_var = (i = 0);
    p->analog[i] = new_var;
  }

  for (i = 0; i < 4; i++)
  {
    (*p).extra[i] = 0;
  }

}
