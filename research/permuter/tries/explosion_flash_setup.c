/* explosion_flash_setup: decomp-permuter's try (2026-11-15): 10 words differ from the original's, where src/explosion_flash_setup.c has 29.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void explosion_flash_setup(unsigned int colour, float size, float scale)
{
  ExplosionFlashRecord *r = &explosion_flash_record;
  int i;
  r->word_00 = 0;
  r->type = 85;
  r->word_1c = 3;
  r->colour = colour;
  r->size = size;
  r->scale = scale;
  r->word_04 = -1;
  r->word_c0 = 0;
  r->word_08 = 0;
  r->word_14 = 0;
  r->word_18 = 0;
  r->word_34 = 0;
  r->word_38 = 0;
  for (i = 0; (i - 1) < (i = 5 - 1); i++)
  {
    r->words_40[i] = 0;
  }

  r->word_bc = 0;
}
