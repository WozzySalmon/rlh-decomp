/* matanim_flip_add 0x14fe80: UNCHECKED (match_check.py: NO MATCH, 36 words differ, ours 44 words, original 46; the
 * body is instruction for instruction the original's but for one register: the original holds the destination
 * rasters pointer in v1 and the entry index in a2, ours has them the other way round (a2 for the destination, v1 for
 * the index), and the original's prologue forms that pointer's address from the section offset before adding the
 * table base (addiu v1,a1,4; addu v1,v1,v0) where ours adds the base first). Copies a texture-flip entry into the
 * first free entry (texture 0) of the section's matanim_flips table; 1 on success, 0 when the section's 16 are all
 * in use (verified from the words: the word at +0x4c, the texture, the bytes at +0x51, +0x50 and +0x44, the period,
 * and the 16 raster words). The copy loop takes the original's shape only as a do ... while (i < 16) with the
 * destination pointer advanced by one entry (21 words) per search step (verified from the words: 84 is the entry's
 * size and the search loop's test is at its end). */
#include "matanim.h"

int matanim_flip_add(MatanimFlip *entry, int section)
{
    int i, j;
    int result = 0;
    void **src = entry->rasters;
    MatanimFlip *f = &matanim_flips[section][0];
    void **dst = f->rasters;

    i = 0;
    do {
        if (f->texture == 0) {
            *(int *)f->unknown_4c = *(int *)entry->unknown_4c;
            f->texture = entry->texture;
            result = 1;
            f->index = entry->index;
            f->period = entry->period;
            f->state = entry->state;
            f->count = entry->count;
            for (j = 15; j >= 0; j--)
                *dst++ = *src++;
            break;
        }
        i++;
        f++;
        dst += 21;
    } while (i < 16);
    return result;
}
