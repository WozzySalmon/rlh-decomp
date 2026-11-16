/* missile_heading_lamps 0x171b60: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the dim
 * level is read as a zero-extended byte into an int before the selection test, an empty asm memory barrier keeps
 * that read inside the loop, the blend result overwrites it so no andi follows, and each arm stores its own byte).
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
    int a;

    for (i = 0; i < 3; i++) {
        if (missile_spinners[i]) {
            c = *(Rgba *)(missile_spinners[i] + 4);
            asm volatile("" ::: "memory");   /* nudge: keeps the dim read inside the loop */
            a = (unsigned char)missile_dim_alpha;
            /* Each arm stores the colour's alpha itself: the bright byte in one, the dim or blended value in the
               other. */
            if (selected < 4 && selected == i) {
                if (1.0f < blend) {
                    c.a = *(volatile unsigned char *)&missile_bright_alpha;
                } else {
                    a = (int)((float)missile_dim_alpha
                          + blend * (float)(missile_bright_alpha - missile_dim_alpha));
                    c.a = a;
                }
            } else {
                c.a = a;
            }
            *(Rgba *)(missile_spinners[i] + 4) = c;
        }
    }
}
