/* pad_clear_connection_state: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/pad_clear_connection_state.c had 4 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void pad_clear_connection_state(int port)
{
  PadPort *p;
 do { (&pad_ports[port])->connection[3] = 0; (&pad_ports[port])->connection[0] = 0; (&pad_ports[port])->connection[1] = 0; } while (0);
  (&pad_ports[port])->connection[2] = 0;
}
