/* overlay_write_vu_constants 0x183cd0: appends the shield-flash overlay's constants to the VU stream: a matrix of
 * 16 words (4 quads), sets the white 255.0 vector, then for a negative flash count one quad pair (1, 1, 1, int 2),
 * else two quads per flash from the record (a value and 128; three of another and a third), and a closing quad (1,
 * 1, 1, 0) that is left unconsumed (verified). */
#include "overlay.h"

void overlay_write_vu_constants(void)
{
    float *p = vu_constants_cursor;
    OverlayFlashes *source;
    int quads = vu_constants_quads;
    int i;
    float *v;

    p[0] = 1.0f;
    vu_constants_cursor = p + 1;
    p[1] = 0.0f;
    vu_constants_cursor = p + 2;
    p[2] = 0.0f;
    vu_constants_cursor = p + 3;
    p[3] = 1.0f;
    vu_constants_cursor = p + 4;
    p[4] = 0.0f;
    vu_constants_cursor = p + 5;
    p[5] = 1.0f;
    vu_constants_cursor = p + 6;
    p[6] = 0.0f;
    vu_constants_cursor = p + 7;
    p[7] = 1.0f;
    vu_constants_cursor = p + 8;
    p[8] = 0.0f;
    vu_constants_cursor = p + 9;
    p[9] = 0.0f;
    vu_constants_cursor = p + 10;
    p[10] = 1.0f;
    vu_constants_cursor = p + 11;
    p[11] = 1.0f;
    vu_constants_cursor = p + 12;
    p[12] = 0.0f;
    vu_constants_cursor = p + 13;
    p[13] = 0.0f;
    vu_constants_cursor = p + 14;
    p[14] = 0.0f;
    vu_constants_cursor = p + 15;
    p[15] = 1.0f;
    vu_constants_cursor = p + 16;
    vu_constants_quads = quads + 4;
    source = overlay_source;
    overlay_white[2] = 255.0f;
    overlay_white[0] = 255.0f;
    overlay_white[1] = 255.0f;
    if (source->count < 0) {
        p = vu_constants_cursor;
        p[0] = 1.0f;
        p[1] = 1.0f;
        p[2] = 1.0f;
        *(int *)&p[3] = 2;
        p += 4;
        p[0] = 1.0f;
        p[2] = 1.0f;
        vu_constants_cursor = p;
        p[1] = 1.0f;
        p[3] = 0.0f;
    }
    v = (float *)source;
    p = vu_constants_cursor;
    for (i = 0; i < source->count; i++) {
        p[1] = 0.0f;
        p[0] = v[10 + 5 * i];
        p[2] = 0.0f;
        *(int *)&p[3] = 128;
        p += 4;
        vu_constants_cursor = p;
        p[0] = v[6 + 5 * i];
        p[1] = v[6 + 5 * i];
        p[2] = v[6 + 5 * i];
        vu_constants_quads = vu_constants_quads + 2;
        p[3] = v[9 + 5 * i];
        p += 4;
        vu_constants_cursor = p;
    }
    p[3] = 0.0f;
    p[2] = 1.0f;
    p[0] = 1.0f;
    p[1] = 1.0f;
}
