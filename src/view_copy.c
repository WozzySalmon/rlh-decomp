/* view_copy 0x175c90: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the 16 doubleword
 * copies are 8-byte struct copies (they don't move past the word copies), y and z of the target go through RwV3d
 * pointers, and the word at +0xc0 is read first and stored after +0xc8's copy).
 * Copies a camera record (Camera) word by word from
 * `src` to `dst` and returns `dst`. The words at +0x0c, +0x1c and +0x3c
 * (the vectors' fourth words) are not copied, as in the original; +0x40 to
 * +0xbf go as 16 doublewords (verified from the disassembly; the role is
 * from the port's notes). */
#include "camera.h"

#define WORD(camera, offset) (*(int *)((char *)(camera) + (offset)))

/* An 8-byte struct: copies of it are not reordered past the word copies around them (GCC treats a struct
 * access as possibly aliasing the int and float ones), as in the original. */
#define FWORD(camera, offset) (*(float *)((char *)(camera) + (offset)))
typedef struct Block8 { long long d; } Block8;
#define BLK(camera, offset) (*(Block8 *)((char *)(camera) + (offset)))

Camera *view_copy(Camera *dst, Camera *src)
{
    RwV3d *st, *dt;
    int section;

    FWORD(dst,0x00) = FWORD(src,0x00);
    WORD(dst, 0x20) = WORD(src, 0x20);
    FWORD(dst,0x04) = FWORD(src,0x04);
    WORD(dst, 0x24) = WORD(src, 0x24);
    FWORD(dst,0x08) = FWORD(src,0x08);
    WORD(dst, 0x28) = WORD(src, 0x28);
    FWORD(dst,0x10) = FWORD(src,0x10);
    WORD(dst,0x38) = WORD(src,0x38);
    st = &src->target;
    dt = &dst->target;
    dt->y = st->y;
    dt->z = st->z;
    FWORD(dst,0x2c) = FWORD(src,0x2c);
    FWORD(dst,0x30) = FWORD(src,0x30);
    FWORD(dst,0x34) = FWORD(src,0x34);
    BLK(dst, 0x40) = BLK(src, 0x40);
    BLK(dst, 0x48) = BLK(src, 0x48);
    BLK(dst, 0x50) = BLK(src, 0x50);
    BLK(dst, 0x58) = BLK(src, 0x58);
    BLK(dst, 0x60) = BLK(src, 0x60);
    BLK(dst, 0x68) = BLK(src, 0x68);
    BLK(dst, 0x70) = BLK(src, 0x70);
    BLK(dst, 0x78) = BLK(src, 0x78);
    BLK(dst, 0x80) = BLK(src, 0x80);
    BLK(dst, 0x88) = BLK(src, 0x88);
    BLK(dst, 0x90) = BLK(src, 0x90);
    BLK(dst, 0x98) = BLK(src, 0x98);
    BLK(dst, 0xa0) = BLK(src, 0xa0);
    BLK(dst, 0xa8) = BLK(src, 0xa8);
    BLK(dst, 0xb0) = BLK(src, 0xb0);
    BLK(dst, 0xb8) = BLK(src, 0xb8);
    section = WORD(src,0xc0);
    WORD(dst, 0xc4) = WORD(src, 0xc4);
    WORD(dst,0xc8) = WORD(src,0xc8); WORD(dst,0xc0)=section;
    WORD(dst, 0xcc) = WORD(src, 0xcc);
    FWORD(dst,0xd0) = FWORD(src,0xd0);
    FWORD(dst,0xd4) = FWORD(src,0xd4);
    FWORD(dst,0xd8) = FWORD(src,0xd8);
    FWORD(dst,0xdc) = FWORD(src,0xdc);
    FWORD(dst,0xe0) = FWORD(src,0xe0);
    WORD(dst,0xe4) = WORD(src,0xe4);
    return dst;
}
