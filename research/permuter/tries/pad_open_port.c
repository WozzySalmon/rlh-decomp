/* pad_open_port: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/pad_open_port.c had 10 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
  *((short *) (b + 0x13a)) = 0;
  scePadPortOpen(port, slot, pad);
  *((int *) (b + 0x128)) = value;
  *((int *) (b + 0x104)) = 0;
  *((int *) (b + 0x108)) = 0;
  *((int *) (b + 0x10c)) = 0;
  *((int *) (b + 0x100)) = 0;
  debug_printf("Pad: port=%d slot=%d opened\n", port, slot);
}
