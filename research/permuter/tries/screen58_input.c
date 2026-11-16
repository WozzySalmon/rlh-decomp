/* screen58_input: decomp-permuter's try (2026-11-16): 0 words differ from the original's, where src/screen58_input.c has 21.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void screen58_input(void)
{
  char name[32];
  int index;
  int level;
  CardObject *card;
  card_get_now();
  card = card_object;
  level = *((int *) ((((char *) card) + 0xc0c) + ((menu_block.card_list.top + menu_block.card_list.row) * 40)));
  sound_pause_all(1);
  level_request(level);
  card_get_now();
  strcpy(name, card_dir_entry_name(card_object, menu_block.card_list.top + menu_block.card_list.row, 0));
  index = 0;
  card = card_get_saved();
  menu_block.card_list.top += 0;
  if (card_find_dir_entry_index(card, name, &index, 0))
  {
    memset(card_load_buffer, 0, 0x1f400);
    ((CardSaveEntry *) (((char *) card->vtable) + 0x38))->fn(((char *) card) + ((CardSaveEntry *) (((char *) card->vtable) + 0x38))->adjust, name, 0x1f400, card_load_buffer, 0);
  }
  save_set_load_mode((level == game_state) ? (3) : (2));
  card_get_now();
  card = card_object;
  card_settings_load(card, menu_block.card_list.top + menu_block.card_list.row);
  game_sub_mode = 0;
  sound_resume_all(0);
  ((CardSaveEntry *) (((char *) card->vtable) + 0x38))->fn = ((CardSaveEntry *) (((char *) card->vtable) + 0x38))->fn;
  screen_pop_to_game();
}
