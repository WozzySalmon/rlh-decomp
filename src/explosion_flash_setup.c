/* explosion_flash_setup 0x1d51b8: fills the static creation record of an
 * explosion's flash actor (type 85) with the colour and the two floats and
 * zeroes the other words it sets (verified). */
#include "explosion.h"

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
    for (i = 0; i < 5; i++)
        r->words_40[i] = 0;
    r->word_bc = 0;
}
