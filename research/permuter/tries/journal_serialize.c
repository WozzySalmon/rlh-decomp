/* journal_serialize: decomp-permuter's try (2026-11-16): 38 words differ from the original's, where src/journal_serialize.c has 40.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int journal_serialize(char *buffer, int mode)
{
  unsigned short counts[10];
  int tmp;
  int *new_var;
  int kind;
  int value;
  int id;
  int extra;
  char *start = buffer;
  int load = mode & 2;
  unsigned int i;
  JournalNode *node;
  int chapter;
  for (i = 0; i < 10; i++)
  {
    counts[i] = 0;
  }

  buffer += serialize_u32(&journal_view, buffer, mode);
  buffer += serialize_u32(&journal_view.unknown_14, buffer, mode);
  buffer += serialize_u32(&journal_view.unknown_18, buffer, mode);
  buffer += serialize_u32(&journal_view.open_entry, buffer, mode);
  buffer += serialize_u32(&journal_view.unknown_b8, buffer, mode);
  buffer += serialize_u32(&journal_view.unknown_bc, buffer, mode);
  for (i = 0; i < 10; i++)
  {
    if (load)
    {
      buffer += serialize_u32(&tmp, buffer, mode);
      counts[i] = tmp;
    }
    else
    {
      counts[i] = journal_view.counts[i];
      tmp = journal_view.counts[i];
      buffer += serialize_u32(&tmp, buffer, mode);
    }
  }

  for (i = 0; i < 10; i++)
  {
    if (load)
    {
      if (counts[i] != 0)
      {
        do
        {
          new_var = &value;
          buffer += serialize_u32(&kind, buffer, mode);
          buffer += serialize_u32(new_var, buffer, mode);
          buffer += serialize_u32(&id, buffer, mode);
          buffer += serialize_u32(&extra, buffer, mode);
          buffer += serialize_u32(&extra, buffer, mode);
          buffer += serialize_u32(&extra, buffer, mode);
          journal_add_entry(kind, value - 44, id, extra, extra, extra);
        }
        while ((--counts[i]) != 0);
      }
    }
    else
    {
      node = journal_view.lists[i];
      if (counts[i] != 0)
      {
        do
        {
          buffer += serialize_u32(&node->kind, buffer, mode);
          buffer += serialize_u32(&node->value, buffer, mode);
          buffer += serialize_u32(&node->id, buffer, mode);
          buffer += serialize_u32(&node->extra, buffer, mode);
          buffer += serialize_u32(&node->extra, buffer, mode);
          buffer += serialize_u32(&node->extra, buffer, mode);
          node = node->next;
        }
        while ((--counts[i]) != 0);
      }
    }
  }

  if (load)
  {
    journal_view.substate = 1;
    chapter = game_state_table[game_state].journal_chapter;
    journal_set_current(journal_view.lists[chapter], chapter);
  }
  for (i = 0; i < 30; i++)
  {
    buffer += serialize_u32(&journal_goals[i], buffer, mode);
  }

  return buffer - start;
}
