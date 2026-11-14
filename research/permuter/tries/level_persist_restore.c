/* level_persist_restore: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/level_persist_restore.c had 13 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void level_persist_restore(int state)
{
  char name[32];
  short *new_var;
  char *entry;
  int i;
  int *record;
  if (((unsigned int) (save_load_mode - 2)) < 3)
  {
    if (!card_object)
    {
      card_object = card_create();
      card_object->vtable->init.fn(((char *) card_object) + card_object->vtable->init.adjust);
    }
    entry = card_dir_entry_name(card_object, menu_block.card_list.top + menu_block.card_list.row, 0);
    save_card_name(state, name);
    if (((unsigned int) (save_load_mode - 2)) < 2)
    {
      strcpy(name, entry);
    }
    if (save_load_mode == 4)
    {
      save_restore(name, checkpoint_size, 74);
    }
    else
    {
      save_restore(name, 0x1f400, 42);
      card_object->vtable->init.adjust++;
      card_object->vtable->init.adjust--;
    }
 do { save_game_to_memory(state, 0x49); checkpoint_present = 1; } while (0);
    save_load_mode = 0;
  }
  else
  {
    for (i = 0; i < 6; i++)
    {
      if (persist_slots[i].state == state)
      {
        persist_data_size(persist_slots[i].data, 0x6000, 22);
        break;
      }
    }

    if ((state != 0) && (state != 74))
    {
      new_var = (short *) (((char *) controlled_actor) + 0x26c);
      record = (int *) (((char *) controlled_actor) + 0x168);
      if (persist_carried_armour > 0)
      {
        record[0xbc / 4] = persist_carried_armour;
      }
      if (persist_carried_armour2 > 0)
      {
        record[0xc0 / 4] = persist_carried_armour2;
      }
      if (persist_carried_health > 0)
      {
        *new_var = persist_carried_health;
      }
    }
    trigger_set(save_section_flag, 1);
    save_section_flag = 255;
    save_game_to_memory(state, 0x49);
    checkpoint_present = 1;
  }
}
