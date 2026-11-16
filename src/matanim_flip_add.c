/* matanim_flip_add 0x14fe80: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the 16 raster
 * words are copied by index (dst[j] = src[j], which makes the loop's two pointer copies), the rasters pointer is
 * formed from the section offset + 4 before the table base is added, and dst is stepped before f).
 * Copies a texture-flip entry into the first free entry (texture 0) of the
 * section's matanim_flips table; 1 on success, 0 when the section's 16 are all in use (verified from the words: the
 * word at +0x4c, the texture, the bytes at +0x51, +0x50 and +0x44, the period, and the 16 raster words). The search
 * is a do ... while (i < 16) stepping the entry pointer and the rasters pointer (21 words = 84 bytes, the entry's
 * size) separately; the copy is indexed (dst[j] = src[j]), which gives the original's two pointer copies. */
#include "matanim.h"

int matanim_flip_add(MatanimFlip *entry, int section)
{
    int i, j;
    int result = 0;
    void **src = entry->rasters;
    /* the original forms the rasters address from the section offset (+4) before adding the table base, as its own pointer: */
    int off = section * sizeof(matanim_flips[0]);
    int off4 = off + 4;
    MatanimFlip *f = (MatanimFlip *)((int)matanim_flips + off);
    void **dst = (void **)((int)matanim_flips + off4);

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
            for (j = 0; j < 16; j++)
                dst[j] = src[j];
            break;
        }
        i++;
        dst += 21;
        f++;
    } while (i < 16);
    return result;
}
