/* stream_file_path_build: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/stream_file_path_build.c has 7.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
