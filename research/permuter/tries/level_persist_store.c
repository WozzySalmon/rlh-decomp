/* level_persist_store: decomp-permuter's try (2026-11-15): 20 words differ from the original's, where src/level_persist_store.c has 36.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void level_persist_store(int state, int next_state)
{
  GameStateRow *row;
  int new_var;
  PersistSlot *slot;
  int *record;
  int end;
  char *data;
  int health;
  int armour;
  int armour2;
  ;
  if (((*((int *) (&(&game_state_table[state])->unknown_10[0]))) == next_state) || ((*((int *) (&(&game_state_table[state])->unknown_10[4]))) == next_state))
  {
    slot = persist_slots;
    health = (int) slot;
    end = health + (6 * (sizeof(PersistSlot)));
    data = persist_slots[0].data;
    do
    {
      if ((slot->state == state) || (slot->state == (-1)))
      {
        slot->state = state;
        *((int *) (data + 0x6000)) = persist_data_size(data, 0x6000, 21);
        break;
      }
      slot++;
      data += sizeof(PersistSlot);
    }
    while (((int) slot) < end);
  }
  else
  {
    slot = persist_slots;
    end = ((int) slot) + (6 * (sizeof(PersistSlot)));
    do
    {
      slot->state = -1;
      slot->size = 0;
      slot++;
    }
    while (((int) slot) < end);
  }
  if (next_state != 0)
  {
    record = (int *) (((char *) controlled_actor) + 0x168);
    health = *((short *) (((char *) controlled_actor) + 0x26c));
    new_var = health <= 0;
    armour = record[0xbc / 4];
    armour2 = record[0xc0 / 4];
    if (new_var)
    {
      health = 0;
    }
    if (!((-1) < armour2))
    {
      armour2 = 0;
    }
    if (!((-1) < armour))
    {
      armour = 0;
    }
    persist_carried_armour2 = armour2;
    persist_carried_armour = armour;
    persist_carried_health = health;
  }
}
