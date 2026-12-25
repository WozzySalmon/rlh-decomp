/* missile_range_lamp 0x171d50: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the two levels are one
 * record, missile_lamp_alpha).
 * Sets the alpha of the missile HUD's range lamp (the OuterRing material, once filed): dim when `range` is not
 * positive; else it pulses on a 30-update cycle: the cycle position (update_counter % 30, as a float, times 1/30 ... times range) scales dim to bright
 * (bright from 1 up) (verified from the words; roles inferred). */
#include "hud.h"
#include "screen.h"

OWN(0x40fe58, MissileLampAlpha missile_lamp_alpha);   /* hud.h names it */

typedef struct { unsigned char r, g, b, a; } Rgba;

void missile_range_lamp(float range)
{
    Rgba c;
    float t;

    if (missile_outer_ring) {
        c = *(Rgba *)(missile_outer_ring + 4);
        if (range <= 0.0f)
            c.a = missile_lamp_alpha.dim;
        else {
            t = range * ((float)(update_counter % 30) * (1.0f / 30.0f * 2.0f / 2.0f));
            {
                int dim = missile_lamp_alpha.dim;

                if (1.0f <= t)
                    c.a = missile_lamp_alpha.bright;
                else
                    c.a = (int)((float)dim + (float)(missile_lamp_alpha.bright - dim) * t);
            }
        }
        *(Rgba *)(missile_outer_ring + 4) = c;
    }
}
