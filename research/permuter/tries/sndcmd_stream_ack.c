/* sndcmd_stream_ack: decomp-permuter's try (2026-11-16): 20 words differ from the original's, where src/sndcmd_stream_ack.c has 23.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int sndcmd_stream_ack(int channel, int value)
{
  if (channel != (-1))
  {
    sndcmd_ack_channel = -1;
    sndcmd_ack_pending = 1;
  }
  sndcmd_begin(9);
  sndcmd_arg(channel);
  sndcmd_arg(value);
  sndcmd_send();
 do { return 1; sndcmd_ack_sent = 1; } while (0);
}
