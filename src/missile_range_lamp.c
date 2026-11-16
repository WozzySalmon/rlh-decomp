/* missile_range_lamp 0x171d50: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * The bright level is read as the byte the lamp stores, through a volatile byte view, which keeps its load in the
 * bright arm as the original's is (the store of each arm stays its own; same value). Sets the alpha of the missile
 * HUD's range lamp (the OuterRing material, once filed): dim when `range` is not
 * positive; else it pulses on a 30-update cycle: the cycle position (update_counter % 30, as a float, times 1/30 ... times range) scales dim to bright
 * (bright from 1 up) (verified from the words; roles inferred). */
#include "hud.h"
#include "screen.h"

/* missile_dim_alpha (0x40fe58) is hud.h's plain AT: the original reaches it gp-relative only in branch delay slots,
 * so it is another file's, and the game's assembler writes it that way (inferred, the matching run's rule). */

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
            {
                int dim = missile_dim_alpha;

                if (1.0f <= t)
                    c.a = *(volatile unsigned char *)&missile_bright_alpha;
                else
                    c.a = (int)((float)dim + (float)(missile_bright_alpha - dim) * t);
            }
        }
        *(Rgba *)(missile_outer_ring + 4) = c;
    }
}
