/* stream_file_path_build: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/stream_file_path_build.c had 7 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void stream_file_path_build(char *path, const char *name)
{
  memcpy(path, stream_path_prefix, 2);
  strcat(path, name);
  strcat(path, stream_path_suffix);
 do { strupr(path); } while (0);
  while ((*path) != 0)
  {
    if ((*path) == '/')
    {
      *path = '\\';
    }
    path++;
  }

}
