/* missile_range_lamp 0x171d50: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 68 words, original 68; the pointer register (a1 against a0) and the bright-alpha arm's addressing differ). Sets the alpha of the missile HUD's range lamp (the OuterRing material, once filed): dim when `range` is not
 * positive; else it pulses on a 30-update cycle: the cycle position (update_counter % 30, as a float, times 1/30 ... times range) scales dim to bright
 * (bright from 1 up) (verified from the words; roles inferred). */
#include "hud.h"
#include "screen.h"

OWN(0x40fe58, int missile_dim_alpha);   /* hud.h names it */

typedef struct { unsigned char r, g, b, a; } Rgba;

void missile_range_lamp(float range)
{
    Rgba c;
    float t;

    if (missile_outer_ring) {
        c = *(Rgba *)(missile_outer_ring + 4);
        if (range <= 0.0f)
            c.a = missile_dim_alpha;
        else {
            t = range * ((float)(update_counter % 30) * (1.0f / 30.0f * 2.0f / 2.0f));
            if (1.0f <= t)
                c.a = missile_bright_alpha;
            else
                c.a = (int)((float)missile_dim_alpha + (float)(missile_bright_alpha - missile_dim_alpha) * t);
        }
        *(Rgba *)(missile_outer_ring + 4) = c;
    }
}
