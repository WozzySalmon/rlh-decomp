/* missile_heading_lamps 0x171b60: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C:
 * the dim case first as one if/else-if chain, each arm storing the alpha byte; the three stores share one sb.
 * It was a forced match before, with an empty asm keeping the dim read inside the loop).
 * Sets the alpha of the missile HUD's three heading lamps (missile_spinners 0 to 2): a lamp is dim
 * (missile_dim_alpha) unless it is the selected one (below 4); that one is bright (missile_bright_alpha) when
 * blend is above 1, else blended from dim by `blend`. The bright level is read through a volatile byte view, as in
 * missile_lock_lamps, and each lamp's colour copy goes back whole (verified from the words; roles inferred). */
#include "hud.h"

OWN(0x40fe58, int missile_dim_alpha);   /* hud.h names it */

typedef struct { unsigned char r, g, b, a; } Rgba;
void missile_heading_lamps(int selected, float blend)
{
    int i;
    Rgba c;

    for (i = 0; i < 3; i++) {
        if (missile_spinners[i]) {
            c = *(Rgba *)(missile_spinners[i] + 4);
            if (selected >= 4 || selected != i)
                c.a = missile_dim_alpha;
            else if (1.0f < blend)
                c.a = *(volatile unsigned char *)&missile_bright_alpha;
            else
                c.a = (int)((float)missile_dim_alpha + blend * (float)(missile_bright_alpha - missile_dim_alpha));
            *(Rgba *)(missile_spinners[i] + 4) = c;
        }
    }
}
