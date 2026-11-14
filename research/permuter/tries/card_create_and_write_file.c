/* card_create_and_write_file: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/card_create_and_write_file.c had 46 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int card_create_and_write_file(CardObject *card, int port, int slot, char *name, void *data, int size)
{
  int result = -1;
  int open_status = result;
  int write_status;
  int close_status;
  int handle;
  int tries;
  tries = card->retries;
  do
  {
    open_status = sceMcOpen(port, slot, name, 512);
    handle = open_status;
    if (handle >= 0)
    {
      sceMcSync(0, 0, &open_status);
      handle = open_status;
    }
  }
  while ((open_status < 0) && ((--tries) != 0));
  if (inline_fn(handle))
  {
    write_status = -1;
    tries = card->retries;
    do
    {
      write_status = sceMcWrite(handle, data, size);
      if (write_status >= 0)
      {
        sceMcSync(0, 0, &write_status);
      }
      tries--;
      if (write_status >= 0)
      {
        break;
      }
    }
    while (tries != 0);
    result = write_status;
    if (result >= 0)
    {
      close_status = -1;
      tries = card->retries;
      do
      {
        close_status = sceMcClose(handle);
        if (close_status >= 0)
        {
          sceMcSync(0, 0, &close_status);
        }
        tries--;
        if (close_status >= 0)
        {
          break;
        }
      }
      while (tries != 0);
      result = close_status;
    }
  }
  return result;
}
