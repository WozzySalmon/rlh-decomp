/* anim_init_record 0x19dba0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the start
 * position is copied member by member through a pointer to root_pos, with the upper_clip and upper_playing stores
 * between x and y/z).
 * Clears both clip layers of an animation record, finds its root frame (frame id 0x12) and stores the start
 * position as the root's last sampled position. */
#include "anim.h"


void anim_init_record(AnimState *anim, RwV3d *start)
{
    RwV3d *p;

    anim->clip = 0;
    anim->playing = 0;
    anim->root_frame = anim_find_frame_by_id(anim, 0x12);
    p = &anim->root_pos;
    p->x = start->x;
    anim->upper_clip = 0;
    anim->upper_playing = 0;
    p->y = start->y;
    p->z = start->z;
}
