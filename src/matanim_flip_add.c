/* matanim_flip_add 0x14fe80: UNCHECKED (match_check.py: NO MATCH, 40 words differ, ours 43 words, original 46; the original keeps the two raster pointers as loop variables of the search loop and its copy loop is entered with them set, ours schedules the loop differently). Copies a texture-flip entry into the first free entry (texture 0) of the section's matanim_flips table; 1 on success, 0 when the section's 16 are all in use (verified from the words: the word at +0x4c, the texture, the bytes at +0x51, +0x50 and +0x44, the period, and the 16 raster words). */
#include "matanim.h"

int matanim_flip_add(MatanimFlip *entry, int section)
{
    int i, j;
    int result = 0;

    for (i = 0; i < 16; i++) {
        MatanimFlip *f = &matanim_flips[section][i];

        if (f->texture == 0) {
            void **src = entry->rasters;
            void **dst = f->rasters;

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
    }
    return result;
}
