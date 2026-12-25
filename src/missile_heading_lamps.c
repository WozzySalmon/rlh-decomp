/* missile_heading_lamps 0x171b60: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the two levels are
 * one record, missile_lamp_alpha, and the dim case comes first in one if/else-if chain, each arm storing the alpha byte).
 * Sets the alpha of the missile HUD's three heading lamps (missile_spinners 0 to 2): a lamp is dim unless it is the
 * selected one (below 4); that one is bright when blend is above 1, else blended from dim by `blend`. Each lamp's colour
 * copy goes back whole (verified from the words; roles inferred). */
#include "hud.h"

OWN(0x40fe58, MissileLampAlpha missile_lamp_alpha);   /* hud.h names it */

typedef struct { unsigned char r, g, b, a; } Rgba;
void missile_heading_lamps(int selected, float blend)
{
    int i;
    Rgba c;

    for (i = 0; i < 3; i++) {
        if (missile_spinners[i]) {
            c = *(Rgba *)(missile_spinners[i] + 4);
            if (selected >= 4 || selected != i)
                c.a = missile_lamp_alpha.dim;
            else if (1.0f < blend)
                c.a = missile_lamp_alpha.bright;
            else
                c.a = (int)((float)missile_lamp_alpha.dim + blend * (float)(missile_lamp_alpha.bright - missile_lamp_alpha.dim));
            *(Rgba *)(missile_spinners[i] + 4) = c;
        }
    }
}
