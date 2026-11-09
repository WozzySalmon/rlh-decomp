/* missile_lock_lamps 0x171c30: UNCHECKED (match_check.py: NO MATCH, 49 words differ, ours 70 words, original 71; same arm layout as missile_heading_lamps: the original reads the bright alpha absolutely in a block of its own and the dim alpha in a delay slot). Sets the alpha of the missile HUD's two lock lamps (CenterRing and InnerRing materials, once both are
 * filed): the first is bright when `locked` is nonzero, else dim; the second likewise, but when locked it blends from dim to bright by
 * `progress` (bright from 1 up, dim up to 0) (verified from the words; roles inferred). */
#include "hud.h"

OWN(0x40fe58, int missile_dim_alpha);   /* hud.h names it */

typedef struct { unsigned char r, g, b, a; } Rgba;

void missile_lock_lamps(int locked, float progress)
{
    Rgba c;

    if (missile_centre_ring && missile_inner_ring) {
        c = *(Rgba *)(missile_centre_ring + 4);
        if (locked)
            c.a = missile_bright_alpha;
        else
            c.a = missile_dim_alpha;
        *(Rgba *)(missile_centre_ring + 4) = c;
        c = *(Rgba *)(missile_inner_ring + 4);
        if (locked) {
            if (1.0f <= progress)
                c.a = missile_bright_alpha;
            else if (progress <= 0.0f)
                c.a = missile_dim_alpha;
            else
                c.a = (int)((float)missile_dim_alpha + (float)(missile_bright_alpha - missile_dim_alpha) * progress);
        } else
            c.a = missile_dim_alpha;
        *(Rgba *)(missile_inner_ring + 4) = c;
    }
}
