/* overlay_write_vu_constants 0x183cd0: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * Appends the shield-flash overlay's constants to the VU stream: a matrix of 16 words (4 quads), sets the white
 * 255.0 vector, then for a negative flash count one quad pair (1, 1, 1, int 2; 1, 1, 1, 0), else two quads per
 * flash from the record (alpha and 128; three of position.x and scale), and a closing quad (1, 1, 1, 0) that is
 * left unconsumed (verified). */
#include "overlay.h"
#include "shield.h"

#define VU_PUT(v) (*(vu_constants_cursor++) = (v))

void overlay_write_vu_constants(void)
{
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
    overlay_white[0] = 255.0f;
    overlay_white[1] = 255.0f;
    overlay_white[2] = 255.0f;
    if (overlay_source->count < 0) {
        vu_constants_cursor[0] = 1.0f;
        vu_constants_cursor[1] = 1.0f;
        vu_constants_cursor[2] = 1.0f;
        *(int *)&vu_constants_cursor[3] = 2;
        vu_constants_cursor += 4;
        vu_constants_cursor[0] = 1.0f;
        vu_constants_cursor[1] = 1.0f;
        vu_constants_cursor[2] = 1.0f;
        vu_constants_cursor[3] = 0.0f;
    }
    for (i = 0; i < overlay_source->count; i++) {
        ShieldEffect *s = (ShieldEffect *)overlay_source;
        vu_constants_cursor[0] = s->hit_points[i].alpha;
        vu_constants_cursor[1] = 0.0f;
        vu_constants_cursor[2] = 0.0f;
        *(int *)&vu_constants_cursor[3] = 128;
        vu_constants_cursor += 4;
        VU_PUT(s->hit_points[i].position.x);
        VU_PUT(s->hit_points[i].position.x);
        VU_PUT(s->hit_points[i].position.x);
        VU_PUT(s->hit_points[i].scale);
        vu_constants_quads += 2;
    }
    vu_constants_cursor[0] = 1.0f;
    vu_constants_cursor[1] = 1.0f;
    vu_constants_cursor[2] = 1.0f;
    vu_constants_cursor[3] = 0.0f;
}
