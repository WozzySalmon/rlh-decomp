/* pad_clear_connection_state: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/pad_clear_connection_state.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void pad_clear_connection_state(int port)
{
  PadPort *p;
 do { (&pad_ports[port])->connection[3] = 0; (&pad_ports[port])->connection[0] = 0; (&pad_ports[port])->connection[1] = 0; } while (0);
  (&pad_ports[port])->connection[2] = 0;
}
