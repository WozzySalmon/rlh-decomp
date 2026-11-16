/* pad_open_port: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/pad_open_port.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void pad_open_port(PadRecord *pad, int port, int slot, int value)
{
  unsigned char *b = (unsigned char *) pad;
  int new_var;
  unsigned char *spare = b + 0x13c;
  unsigned char *motors = b + 0x148;
  unsigned char *gains = b + 0x14e;
  int i;
  for (i = 0; i < 6; i++)
  {
    motors[i] = 0;
    gains[i] = 0xff;
  }

  for (i = 0; i < 12; i++)
  {
    spare[i] = 0;
  }

  b[0x14e] = 0;
  b[0x14f] = 1;
  pad->port = port;
  new_var = pad_library_ready;
  pad->slot = slot;
  *((int *) (b + 0x11c)) = 0;
  *((short *) (b + 0x118)) = 0;
  *((int *) (b + 0x12c)) = 0;
  *((int *) (b + 0x120)) = 0;
  if (!new_var)
  {
    scePadInit(port);
    debug_printf("Pad: Initialised Pad Module\n");
    pad_library_ready = 1;
  }
  b[0x130] = 0;
  b[0x131] = 0;
  b[0x132] = 0;
  b[0x133] = 0;
  *((short *) (b + 0x134)) = 0;
  *((short *) (b + 0x136)) = 0;
  *((short *) (b + 0x138)) = 0;
  new_var = 0;
  *((short *) (b + 0x13a)) = new_var;
  scePadPortOpen(port, slot, pad);
  *((int *) (b + 0x128)) = value;
  *((int *) (b + 0x104)) = new_var;
  *((int *) (b + 0x108)) = new_var;
  *((int *) (b + 0x10c)) = new_var;
  *((int *) (b + 0x100)) = new_var;
  debug_printf("Pad: port=%d slot=%d opened\n", port, slot);
}
