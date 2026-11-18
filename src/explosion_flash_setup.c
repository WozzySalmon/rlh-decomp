/* explosion_flash_setup 0x1d51b8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, r916 left a
 * 3-word sched2 reorder; writing the first zero store as *(void **)&r->word_00 = 0 gives it a pointer alias set,
 * so the two constants stay above the store and all 25 words match).
 * Fills the static creation record of an
 * explosion's flash actor (type 85) with the colour and the two floats and
 * zeroes the other words it sets (verified). */
#include "explosion.h"

void explosion_flash_setup(unsigned int colour, float size, float scale)
{
    ExplosionFlashRecord *r = &explosion_flash_record;
    /* nudge: pointer alias set keeps this zero store below the two li's (r1158). */
    *(void **)&r->word_00 = 0;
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
    r->words_40[0] = 0;
    r->words_40[1] = 0;
    r->words_40[2] = 0;
    r->words_40[3] = 0;
    r->words_40[4] = 0;
    do {
        r->word_bc = 0;
    } while (0);
}
