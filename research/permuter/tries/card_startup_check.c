/* card_startup_check: decomp-permuter's try (2026-11-22): 14 words differ from the original's, where src/card_startup_check.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void card_startup_check(CardObject *card)
{
  CardVtable *new_var;
  card->saved_progress = 2;
  if (!card_object)
  {
    CardVtable *vt;
    card_object = card_create();
    vt = card_object->vtable;
    vt->init.fn(((char *) card_object) + vt->init.adjust);
  }
  card_refresh_status(card_object);
  if (!card_object)
  {
    CardVtable *vt;
    card_object = card_create();
    vt = card_object->vtable;
    vt->init.fn(((char *) card_object) + vt->init.adjust);
  }
  if (!(card_get_status_flags(card_object, 0) & 0x10))
  {
    if (!card_object)
    {
      CardVtable *vt;
      card_object = card_create();
      new_var = card_object->vtable;
      vt = new_var;
      vt->init.fn(((char *) card_object) + vt->init.adjust);
    }
    if (card_status_has_bit_0x100(card_object, 0))
    {
      if (!card_object)
      {
        CardVtable *vt;
        card_object = card_create();
        vt = card_object->vtable;
        new_var = vt;
        new_var->init.fn(((char *) card_object) + vt->init.adjust);
      }
      if (card_object->vtable->count.fn(((char *) card_object) + card_object->vtable->count.adjust, 0) > 0)
      {
        card_build_save_slot_list();
      }
    }
  }
}
