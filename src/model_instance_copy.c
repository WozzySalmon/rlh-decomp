/* model_instance_copy 0x1c2c38: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the clump store goes through a char-pointer view, start_record through a v0-pinned temporary, and two empty asm statements order the prologue's address adds and the name loop's constants).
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
    /* nudge: the empty asm keeps the from_centre addiu ahead of this one's */
    float *to_extra = ({ asm volatile(""); (float *)to->unknown_68; });
    float *from_extra = (float *)from->unknown_68;
    int i = 19;
    char *src = from->name;
    /* nudge: the original reloads start_record into v0, not the clump's v1 */
    register char *tail asm("$2");
    /* nudge: keeps the name loop's -1 behind its counter and source pointer */
    asm volatile("");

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
    src = from->clump;
    to_centre->z = from_centre->z;
    to->frame_anims = from->frame_anims;
    to->interp = from->interp;
    to->multi_morph = from->multi_morph;
    *(int *)&to->unknown_50[0] = *(int *)&from->unknown_50[0];
    to->root_motion = from->root_motion;
    *(int *)to->unknown_58 = *(int *)from->unknown_58;
    to->user_count = from->user_count;
    /* nudge: a char-pointer view gives the clump store its own alias set, so it stays
     * behind the +0x64 and +0x60 loads */
    *(char **)&to->clump = src;
    to->load_bytes = from->load_bytes;
    tail = (char *)from->start_record;
    to->scale = from->scale;
    {
        float *d = to_extra;
        float *e = from_extra;
        int j;

        for (j = 2; j != -1; j--)
            *d++ = *e++;
    }
    to->start_record = tail;
    *(Copy64 *)to->frame = *(Copy64 *)from->frame;
    return to;
}
