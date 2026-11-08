/* view_copy 0x175c90: copies a camera record (Camera) word by word from
 * `src` to `dst` and returns `dst`. The words at +0x0c, +0x1c and +0x3c
 * (the vectors' fourth words) are not copied, as in the original; +0x40 to
 * +0xbf go as 16 doublewords (verified from the disassembly; the role is
 * from the port's notes). */
#include "camera.h"

#define WORD(camera, offset) (*(int *)((char *)(camera) + (offset)))

Camera *view_copy(Camera *dst, Camera *src)
{
    int i;

    WORD(dst, 0x00) = WORD(src, 0x00);
    WORD(dst, 0x20) = WORD(src, 0x20);
    WORD(dst, 0x04) = WORD(src, 0x04);
    WORD(dst, 0x24) = WORD(src, 0x24);
    WORD(dst, 0x08) = WORD(src, 0x08);
    WORD(dst, 0x28) = WORD(src, 0x28);
    WORD(dst, 0x10) = WORD(src, 0x10);
    WORD(dst, 0x38) = WORD(src, 0x38);
    WORD(dst, 0x14) = WORD(src, 0x14);
    WORD(dst, 0x18) = WORD(src, 0x18);
    WORD(dst, 0x2c) = WORD(src, 0x2c);
    WORD(dst, 0x30) = WORD(src, 0x30);
    WORD(dst, 0x34) = WORD(src, 0x34);
    for (i = 0x40; i < 0xc0; i += 8)
        *(long long *)((char *)dst + i) = *(long long *)((char *)src + i);
    for (i = 0xc0; i <= 0xe4; i += 4)
        WORD(dst, i) = WORD(src, i);
    return dst;
}
