/* rw_file_gets: decomp-permuter's try (2026-11-16): 3 words differ from the original's, where src/rw_file_gets.c has 27.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
char *rw_file_gets(char *buffer, int size, void *file)
{
  int count;
  int i;
  char *p;
  int new_var;
  if (!buffer)
  {
    __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 437, "buffer");
  }
  new_var = 1;
  if (!file)
  {
    __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 438, "fptr");
  }
  count = rw_file_read(buffer, new_var, size - new_var, file);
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
        rw_file_seek(file, i - count, new_var);
        return buffer;
      }
      if ((((*p) == '\r') && (i < (count - new_var))) && (p[new_var] == '\n'))
      {
        memcpy(p, p + new_var, (count - i) - new_var);
        count--;
      }
      else
        if (new_var)
      {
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
      }
      if (!(i < count))
      {
        break;
      }
    }

  }
  return buffer;
}
