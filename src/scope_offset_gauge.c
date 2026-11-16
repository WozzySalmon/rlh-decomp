/* scope_offset_gauge 0x170cd0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since two
 * register pins (compiler nudges, no call in the function): the 255 in a3, and the first material pointer loaded
 * into v1).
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
        register unsigned char *first asm("$3"); /* nudge: the original loads the first material pointer into v1 */
        float six = 6.0f;
        float scaled = offset * six;
        float reach = six - scaled;
        int reach_index = (int)reach;
        unsigned char *base;
        register unsigned char full asm("$7");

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
