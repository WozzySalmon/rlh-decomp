/* card_create_and_write_file: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/card_create_and_write_file.c has 46.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
    open_status = inline_fn2(port, slot, name, 512);
    handle = open_status;
    if (inline_fn(handle))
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
      if (inline_fn(write_status))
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
    if (inline_fn(result))
    {
      close_status = -1;
      tries = card->retries;
      do
      {
        close_status = sceMcClose(handle);
        if (inline_fn(close_status))
        {
          sceMcSync(0, 0, &close_status);
        }
        tries--;
        if (inline_fn(close_status))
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
