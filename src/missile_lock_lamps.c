/* missile_lock_lamps 0x171c30: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the two levels are one
 * record, missile_lamp_alpha).
 * Sets the alpha of the missile HUD's two lock lamps (CenterRing and InnerRing materials, once both are
 * filed): the first is bright when `locked` is nonzero, else dim; the second likewise, but when locked it blends from dim to bright by
 * `progress` (bright from 1 up, dim up to 0) (verified from the words; roles inferred). */
#include "hud.h"

OWN(0x40fe58, MissileLampAlpha missile_lamp_alpha);   /* hud.h names it */

typedef struct { unsigned char r, g, b, a; } Rgba;

void missile_lock_lamps(int locked, float progress)
{
    Rgba c;

    if (missile_centre_ring && missile_inner_ring) {
        c = *(Rgba *)(missile_centre_ring + 4);
        if (locked)
            c.a = missile_lamp_alpha.bright;
        else
            c.a = missile_lamp_alpha.dim;
        *(Rgba *)(missile_centre_ring + 4) = c;
        c = *(Rgba *)(missile_inner_ring + 4);
        if (locked) {
            if (1.0f <= progress)
                c.a = missile_lamp_alpha.bright;
            else if (progress <= 0.0f)
                c.a = missile_lamp_alpha.dim;
            else
                c.a = (int)((float)missile_lamp_alpha.dim + (float)(missile_lamp_alpha.bright - missile_lamp_alpha.dim) * progress);
        } else
            c.a = missile_lamp_alpha.dim;
        *(Rgba *)(missile_inner_ring + 4) = c;
    }
}
