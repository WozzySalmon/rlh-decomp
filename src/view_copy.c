/* view_copy 0x175c90: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the 16 doubleword
 * copies are 8-byte struct copies (they don't move past the word copies), y and z of the target go through RwV3d
 * pointers, and the word at +0xc0 is read first and stored after +0xc8's copy).
 * Copies a camera record (Camera) word by word from
 * `src` to `dst` and returns `dst`. The named fields go by name; the words
 * Camera leaves unnamed (+0x20, +0x24, +0x28, +0x40 to +0x7f) go by offset.
 * The words at +0x0c, +0x1c and +0x3c (the vectors' fourth words) are not
 * copied, as in the original; +0x40 to +0xbf go as 16 doublewords (verified
 * from the disassembly; the role is from the port's notes). */
#include "camera.h"

#define WORD(camera, offset) (*(int *)((char *)(camera) + (offset)))

/* An 8-byte struct: copies of it are not reordered past the word copies around them (GCC treats a struct
 * access as possibly aliasing the int and float ones), as in the original. */
typedef struct Block8 { long long d; } Block8;
#define BLK(camera, offset) (*(Block8 *)((char *)(camera) + (offset)))

Camera *view_copy(Camera *dst, Camera *src)
{
    RwV3d *st, *dt;
    int section;

    dst->eye.x = src->eye.x;
    WORD(dst, 0x20) = WORD(src, 0x20);
    dst->eye.y = src->eye.y;
    WORD(dst, 0x24) = WORD(src, 0x24);
    dst->eye.z = src->eye.z;
    WORD(dst, 0x28) = WORD(src, 0x28);
    dst->target.x = src->target.x;
    dst->scene_spline = src->scene_spline;
    st = &src->target;
    dt = &dst->target;
    dt->y = st->y;
    dt->z = st->z;
    dst->eye_offset_distance = src->eye_offset_distance;
    dst->scene_distance = src->scene_distance;
    dst->fov = src->fov;
    BLK(dst, 0x40) = BLK(src, 0x40);
    BLK(dst, 0x48) = BLK(src, 0x48);
    BLK(dst, 0x50) = BLK(src, 0x50);
    BLK(dst, 0x58) = BLK(src, 0x58);
    BLK(dst, 0x60) = BLK(src, 0x60);
    BLK(dst, 0x68) = BLK(src, 0x68);
    BLK(dst, 0x70) = BLK(src, 0x70);
    BLK(dst, 0x78) = BLK(src, 0x78);
    *(Block8 *)&dst->view[0][0] = *(Block8 *)&src->view[0][0];
    *(Block8 *)&dst->view[0][2] = *(Block8 *)&src->view[0][2];
    *(Block8 *)&dst->view[1][0] = *(Block8 *)&src->view[1][0];
    *(Block8 *)&dst->view[1][2] = *(Block8 *)&src->view[1][2];
    *(Block8 *)&dst->view[2][0] = *(Block8 *)&src->view[2][0];
    *(Block8 *)&dst->view[2][2] = *(Block8 *)&src->view[2][2];
    *(Block8 *)&dst->view[3][0] = *(Block8 *)&src->view[3][0];
    *(Block8 *)&dst->view[3][2] = *(Block8 *)&src->view[3][2];
    section = src->section;
    dst->debug_draw_enabled = src->debug_draw_enabled;
    dst->placed = src->placed; dst->section = section;
    dst->near_actors_solid = src->near_actors_solid;
    dst->shake_amplitude = src->shake_amplitude;
    dst->shake_period = src->shake_period;
    dst->shake_decay = src->shake_decay;
    dst->shake_duration = src->shake_duration;
    dst->shake_step = src->shake_step;
    dst->shake_enabled = src->shake_enabled;
    return dst;
}
