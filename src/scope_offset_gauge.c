/* scope_offset_gauge 0x170cd0: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 95 words, original 95;
 * the colour pointer, the 255 and the target pointer sit in other registers (ours a2, a1 and a3; the original a1,
 * a3 and a2); 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The
 * forced match's notes: the 255 is pinned to a3.
 * lights the scope HUD's 12-segment offset gauge (scope_bearing_materials) once the model is filed
 * (scope_bearing_geometry), for an aiming offset of -1 to 1. Each segment's colour bytes are those of segment 0's material (as the original
 * reads them: the colour pointer is taken once, before the loop) and its alpha is: 32 when the offset is beyond +-1; when its
 * six-fold is within +-1 (on target), 255 and white for segments 5 and 6, else 32; otherwise 128 for the segments between the centre
 * (6) and the one the offset reaches (6 - 6 * offset), else 32 (verified from the words; roles inferred). */
#include "hud.h"
#include "maths.h"

OWN(0x40fdc8, int scope_bearing_geometry);

typedef struct { unsigned char r, g, b, a; } Rgba;

void scope_offset_gauge(float offset)
{
    int i;

    if (scope_bearing_geometry) {
        unsigned char *first;
        float six = 6.0f;
        float scaled = offset * six;
        float reach = six - scaled;
        int reach_index = (int)reach;
        unsigned char *base;
        unsigned char full;

        first = scope_bearing_materials[0];
        base = (unsigned char *)&((RpMaterial *)first)->color;
        i = 0;
        full = 255;
        for (; i < 12; i++) {
            unsigned char *material = scope_bearing_materials[i];
            Rgba c;
            int alpha;

            c.r = base[0];
            c.b = base[2];
            c.g = base[1];
            if (1.0f < offset || offset < -1.0f) {
                alpha = 32;
            } else if (fabsf(scaled) < 1.0f) {
                if ((float)i == six) {
                    c.g = full;
                    alpha = 255;
                    c.b = full;
                    c.r = full;
                } else if ((float)i == 5.0f) {
                    c.g = full;
                    alpha = 255;
                    c.b = full;
                    c.r = full;
                } else {
                    alpha = 32;
                }
            } else if (0.0f < offset) {
                if ((float)i >= six || i < reach_index)
                    alpha = 32;
                else
                    alpha = 128;
            } else {
                if ((float)i < six || reach < (float)i)
                    alpha = 32;
                else
                    alpha = 128;
            }
            c.a = alpha;
            *(Rgba *)&((RpMaterial *)material)->color = c;
        }
    }
}
