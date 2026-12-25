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
    r->flags = 3;
    r->colour = colour;
    r->intensity = size;
    r->radius = scale;
    r->section = -1;
    r->on = 0;
    r->word_08 = 0;
    r->flag_a = 0;
    r->flag_b = 0;
    r->cone = 0;
    r->anim = 0;
    r->phase_length[0] = 0;
    r->phase_length[1] = 0;
    r->phase_length[2] = 0;
    r->phase_length[3] = 0;
    r->phase_time = 0;
    do {
        r->world_light = 0;
    } while (0);
}
