/* journal_list_input: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/journal_list_input.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void journal_list_input(void)
{
  int first;
  unsigned int tmp;
  unsigned int ufirst;
  JournalNode *node;
  JournalNode *entry;
  unsigned int pressed;
  if ((pad_ports[0].analog[1] == 0) || (journal_stick_frames == 5))
  {
    journal_stick_frames = 0;
    journal_stick_fresh = 1;
  }
  if ((pad_ports[0].analog[1] != 0) && (journal_stick_fresh == 0))
  {
    journal_stick_frames = journal_stick_frames + 1;
  }
  if (journal_stick_fresh != 0)
  {
    if (pad_ports[0].analog[1] < 0)
    {
      journal_stick_fresh = 0;
      node = journal_view.current;
      if ((node != 0) && (node->prev != 0))
      {
        journal_set_current(node->prev, journal_view.chapter);
        tmp = (unsigned short) (journal_view.selected - 1);
        ufirst = journal_view.first_visible;
        journal_view.selected = journal_view.selected - 1;
        if (tmp < ufirst)
        {
          journal_view.first_visible = ufirst - 1;
        }
      }
    }
  }
  if ((journal_stick_fresh != 0) && (pad_ports[0].analog[1] > 0))
  {
    journal_stick_fresh = 0;
    node = journal_view.current;
    if ((node != 0) && (node->next != 0))
    {
      journal_set_current(node->next, journal_view.chapter);
      first = journal_view.first_visible;
      journal_view.selected = journal_view.selected + 1;
      if ((first + 9) < journal_view.selected)
      {
        journal_view.first_visible = first + 1;
      }
    }
  }
  if (journal_view.list_scroll != journal_view.list_scroll_target)
  {
    if (journal_view.list_scroll < journal_view.list_scroll_target)
    {
      journal_view.list_scroll = ((journal_view.list_scroll + 20) < journal_view.list_scroll_target) ? (journal_view.list_scroll + 20) : (journal_view.list_scroll_target);
    }
    else
    {
      journal_view.list_scroll = (journal_view.list_scroll_target < (journal_view.list_scroll - 20)) ? (journal_view.list_scroll - 20) : (journal_view.list_scroll_target);
    }
  }
  if (pad_ports[0].pressed & 0x40)
  {
    entry = journal_view.current;
    if ((entry != 0) && (entry->kind == 0))
    {
 do { journal_view.substate = 2; journal_view.open_entry = entry->extra; } while (0);
      journal_view.entry_scroll = 0;
      journal_view.entry_scroll_target = 0;
    }
  }
  pressed = pad_ports[0].pressed;
  if (pressed & 0x4000)
  {
    journal_view.substate = 3;
  }
  if (pressed & 0x4)
  {
    journal_view.substate = 1;
  }
  if (pressed & 0x8)
  {
    journal_view.substate = 1;
  }
}
