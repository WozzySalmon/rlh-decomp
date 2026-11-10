/* card_read_file: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/card_read_file.c had 18 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int card_read_file(CardObject *card, void *buffer, int size)
{
  int new_var;
  int status;
  int result;
  int handle;
  int tries;
  if ((*((int *) (((char *) card) + 0x494))) < 0)
  {
    __assert(memcard_source_file, 947, "CurrentPort>=0");
  }
  result = -1;
  card_refresh_status(card);
  handle = *((int *) (((char *) card) + 0x480));
  if ((handle >= 0) && (card->status[*((int *) (((char *) card) + 0x494))][card->slot].flags & 4))
  {
    status = result;
    tries = card->retries;
    do
    {
      status = sceMcRead(handle, buffer, size);
      new_var = status;
      if (new_var >= 0)
      {
        sceMcSync(0, 0, &status);
      }
    }
    while ((status < 0) && ((--tries) != 0));
    result = status;
  }
  return result;
}
