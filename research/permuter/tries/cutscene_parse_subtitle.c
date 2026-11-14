/* cutscene_parse_subtitle: decomp-permuter's try (2026-11-13): 21 words differ from the original's, where src/cutscene_parse_subtitle.c has 54.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void cutscene_parse_subtitle(char *line)
{
  char buf[16];
  int n;
  char c;
  buf[0] = ' ';
  buf[1] = ' ';
  buf[2] = ' ';
  buf[3] = ' ';
  if ((*line) == ' ')
  {
    do
    {
      line++;
    }
    while ((*line) == ' ');
  }
  n = 0;
  c = *line;
  if (c != ' ')
  {
    char next;
    do
    {
      buf[n] = c;
      line++;
      c = (next = *line);
      n++;
    }
    while (next != ' ');
  }
  sscanf(buf, "%d", &n);
  if ((*line) == ' ')
  {
    do
    {
      line++;
    }
    while ((*line) == ' ');
  }
  cutscene_subtitles[n] = line;
}
