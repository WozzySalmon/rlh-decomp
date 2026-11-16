/* scope_ready_bar 0x170c08: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * sets the alpha of the scope HUD's eight ready-bar segment materials (scope_power_materials) from a 0 to 1 fill
 * value:
 * once the model is filed (scope_power_geometry), segment i gets 32 when the fill (times 8, less i) is below 0, 255 when it is 1 or more, else
 * 32 + 222 times it; the segment's colour bytes are kept (verified from the words; roles inferred). */
#include "hud.h"

OWN(0x40fdc4, int scope_power_geometry);

typedef struct { unsigned char r, g, b, a; } Rgba;

void scope_ready_bar(float fill)
{
    int i;

    if (scope_power_geometry) {
        for (i = 0; i < 8; i++) {
            unsigned char *material = scope_power_materials[i];
            unsigned char *colour;
            Rgba c;
            int alpha;
            float level = fill * 8.0f - (float)i;

            c.r = ((RpMaterial *)material)->color.red;
            colour = (unsigned char *)&((RpMaterial *)material)->color;
            c.b = colour[2];
            c.g = colour[1];
            if (level < 0.0f)
                alpha = 32;
            else if (1.0f <= level)
                alpha = 255;
            else
                alpha = (int)(level * 222.0f) + 32;
            c.a = alpha;
            *(Rgba *)&((RpMaterial *)material)->color = c;
        }
    }
}
