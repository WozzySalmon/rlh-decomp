/* card_settings_store: decomp-permuter's try (2026-11-13): 8 words differ from the original's, where src/card_settings_store.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int card_settings_store(CardObject *card, CardSettings *out)
{
  float status[28];
  CardSettings **new_var;
  sound_get_status_block(status);
  out->brightness = brightness;
  new_var = &out;
  (*new_var)->sound_mode = ((int *) status)[15];
  out->volume = (int) (((status[6] * 100.0f) + 1.0f) / 10.0f);
  out->word_18 = screen05_toggle;
  (*new_var)->scheme = (unsigned char) pad_ports[0].unknown_1c0[0];
  (*new_var)->vibration = pad_ports[0].vibration_off;
  (*new_var)->arm_toggle = player_arm_toggle;
}
