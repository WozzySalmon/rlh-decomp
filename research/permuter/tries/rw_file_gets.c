/* rw_file_gets: decomp-permuter's try (2026-11-13): 10 words differ from the original's, where src/rw_file_gets.c has 27.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
char *rw_file_gets(char *buffer, int size, void *file)
{
  int count;
  int i;
  char *p;
  if (!buffer)
  {
    __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 437, "buffer");
  }
  if (!file)
  {
    __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 438, "fptr");
  }
  count = rw_file_read(buffer, 1, size - 1, file);
  i = 0;
  if (count == 0)
  {
    return 0;
  }
  if (count > 0)
  {
    p = buffer;
    for (;;)
    {
      if ((*p) == '\n')
      {
        i++;
        buffer[i] = 0;
        rw_file_seek(file, i - count, 1);
        return buffer;
      }
      if ((((*p) == '\r') && (i < (count - 1))) && (p[1] == '\n'))
      {
        memcpy(p, p + 1, (count - i) - 1);
        count--;
      }
      else
        if (count)
      {
        p++;
        i++;
      }
      else
      {
        p++;
        i++;
      }
      if (!(i < count))
      {
        break;
      }
    }

  }
  return buffer;
}
