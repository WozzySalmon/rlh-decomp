/* model_instance_copy 0x1c2c38: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 80 words, original 80;
 * the prologue's two hoisted address adds (to_extra and from_centre) come in the other order, and at the tail our
 * clump store (+0x40) goes right after the user count's where the original keeps it back until after the +0x64 and
 * +0x60 loads, so its +0x74 word is loaded later and into v0 instead of v1).
 * Copies a 0xc0-byte model record: the first 20 bytes of its name (the name, +0x00 to +0x13, byte by byte), the box (size, centre), the clump, the words at +0x44 to +0x64, the 3 floats at +0x68 and the word at +0x74, then the 4x4 frame matrix (+0x80, as 8 doubles); +0x14 to +0x1f, +0x3c, +0x78 to +0x7f are not copied. Returns `to` (verified from the words). */
#include "model.h"

typedef struct { long word[8]; } Copy64;   /* 8-byte aligned, so the copy is ld/sd */

void *model_instance_copy(void *to_, void *from_)
{
    ModelRecord *to = to_;
    ModelRecord *from = from_;
    RwV3d *from_size = &from->size;
    RwV3d *to_size = &to->size;
    RwV3d *from_centre = &from->centre;
    RwV3d *to_centre = &to->centre;
    float *to_extra = (float *)to->unknown_68;
    float *from_extra = (float *)from->unknown_68;
    int i = 19;
    char *src = from->name;

    for (; i != -1; i--)
        {
        *(char *)to_ = *src++;
        to_ = (char *)to_ + 1;
    }
    to->size.x = from->size.x;
    to_size->y = from_size->y;
    to_size->z = from_size->z;
    to->centre.x = from->centre.x;
    to_centre->y = from_centre->y;
    to_centre->z = from_centre->z;
    to->frame_anims = from->frame_anims;
    to->interp = from->interp;
    *(int *)&to->unknown_4c[0] = *(int *)&from->unknown_4c[0];
    *(int *)&to->unknown_4c[4] = *(int *)&from->unknown_4c[4];
    to->root_motion = from->root_motion;
    *(int *)to->unknown_58 = *(int *)from->unknown_58;
    to->user_count = from->user_count;
    to->clump = from->clump;
    *(int *)to->unknown_60 = *(int *)from->unknown_60;
    to->scale = from->scale;
    {
        float *d = to_extra;
        float *e = from_extra;
        int j;

        for (j = 2; j != -1; j--)
            *d++ = *e++;
    }
    to->start_record = from->start_record;
    *(Copy64 *)to->frame = *(Copy64 *)from->frame;
    return to;
}
