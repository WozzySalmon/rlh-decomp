/* cutscene_load_subtitles: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/cutscene_load_subtitles.c has 3.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void cutscene_load_subtitles(void)
{
  int count;
  unsigned long long new_var;
  int i;
  int j;
  int comma;
  *((int *) (&cutscene_current_actor)) = -1;
  cutscene_audio_index = 0;
  memset(cutscene_subtitles, 0, 8000);
  count = language_get();
  if (count == 0)
  {
    return;
  }
  for (i = 1; i < (count + 1); i++)
  {
    const char *key = "Cutscene";
    char *text = inner_thought_find(i);
    for (j = 0; j < 25; j++)
    {
      new_var = *text;
      if (new_var != (*key))
      {
        break;
      }
      text++;
      comma = ',';
      new_var = *text;
      if (new_var == comma)
      {
        cutscene_parse_subtitle(text + 1);
        break;
      }
      key++;
    }

  }

}
