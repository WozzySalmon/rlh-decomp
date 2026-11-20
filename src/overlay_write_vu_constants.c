/* overlay_write_vu_constants 0x183cd0: appends the shield-flash overlay's constants to the VU stream: a matrix of
 * 16 words (4 quads), sets the white 255.0 vector, then for a negative flash count one quad pair (1, 1, 1, int 2),
 * else two quads per flash from the record (a value and 128; three of another and a third), and a closing quad (1,
 * 1, 1, 0) that is left unconsumed (verified). The matrix and each flash's second quad are written a word at a
 * time through the cursor global, *vu_constants_cursor++ (the original stores the cursor after every word, verified);
 * the flash's first quad and the lone pair through a local copy, the cursor stored once. Not yet the original's
 * words: 151 differ (ours 161 words, original 155); the original computes each new cursor value in one register,
 * just before its store, where ours computes them all first; and it reloads the cursor before the lone pair
 * (open). */
#include "overlay.h"

#define VU_PUT(v) (*vu_constants_cursor++ = (v))

void overlay_write_vu_constants(void)
{
    OverlayFlashes *source;
    float *p;
    int i;

    VU_PUT(1.0f);
    VU_PUT(0.0f);
    VU_PUT(0.0f);
    VU_PUT(1.0f);
    VU_PUT(0.0f);
    VU_PUT(1.0f);
    VU_PUT(0.0f);
    VU_PUT(1.0f);
    VU_PUT(0.0f);
    VU_PUT(0.0f);
    VU_PUT(1.0f);
    VU_PUT(1.0f);
    VU_PUT(0.0f);
    VU_PUT(0.0f);
    VU_PUT(0.0f);
    VU_PUT(1.0f);
    vu_constants_quads += 4;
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
    for (i = 0; i < source->count; i++) {
        p = vu_constants_cursor;
        p[1] = 0.0f;
        p[0] = source->words[4 + 5 * i];
        p[2] = 0.0f;
        *(int *)&p[3] = 128;
        vu_constants_cursor = p + 4;
        VU_PUT(source->words[5 * i]);
        VU_PUT(source->words[5 * i]);
        VU_PUT(source->words[5 * i]);
        vu_constants_quads += 2;
        VU_PUT(source->words[3 + 5 * i]);
    }
    p = vu_constants_cursor;
    p[3] = 0.0f;
    p[2] = 1.0f;
    p[0] = 1.0f;
    p[1] = 1.0f;
}
