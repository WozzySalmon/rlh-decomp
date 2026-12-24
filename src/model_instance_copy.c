/* model_instance_copy 0x1c2c38: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the size and
 * centre are copied whole, the fields follow in their own order, and the start record is copied as a word).
 * Copies a 0xc0-byte model record: the first 20 bytes of its name (the name, +0x00 to +0x13, byte by byte), the box
 * (size, centre), the clump, the words at +0x44 to +0x64, the 3 floats at +0x68 and the word at +0x74, then the 4x4
 * frame matrix (+0x80, as 8 doubles); +0x14 to +0x1f, +0x3c, +0x78 to +0x7f are not copied. Returns `to` (verified
 * from the words). */
#include "model.h"

typedef struct { long word[8]; } Copy64;   /* 8-byte aligned, so the copy is ld/sd */

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void *model_instance_copy(void *to_, void *from_)
{
    ModelRecord *to = to_;
    ModelRecord *from = from_;
    {
        int i = 19;
        char *d = to->name;
        char *s = from->name;

        for (; i != -1; i--)
            *d++ = *s++;
    }
    copy_vec3(&to->size, &from->size);
    copy_vec3(&to->centre, &from->centre);
    to->clump = from->clump;
    to->frame_anims = from->frame_anims;
    to->interp = from->interp;
    to->multi_morph = from->multi_morph;
    *(int *)&to->unknown_50[0] = *(int *)&from->unknown_50[0];
    to->root_motion = from->root_motion;
    *(int *)to->unknown_58 = *(int *)from->unknown_58;
    to->user_count = from->user_count;
    to->load_bytes = from->load_bytes;
    to->scale = from->scale;
    {
        float *d = (float *)to->unknown_68;
        float *s = (float *)from->unknown_68;
        int i;

        for (i = 2; i != -1; i--)
            *d++ = *s++;
    }
    *(int *)&to->start_record = *(int *)&from->start_record;
    *(Copy64 *)to->frame = *(Copy64 *)from->frame;
    return to;
}
