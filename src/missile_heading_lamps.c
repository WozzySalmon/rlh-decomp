/* missile_heading_lamps 0x171b60: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the dim
 * level is read as a zero-extended byte into an int before the selection test (kept inside the loop by an empty
 * asm memory barrier, a compiler nudge), the blend value overwrites it, and one shared store writes either, so no
 * andi).
 * The bright level is read through a volatile byte view, as in missile_lock_lamps, which keeps its load in its own
 * arm; the bright arm jumps past the shared store. Sets the alpha of the missile HUD's three heading lamps
 * (missile_spinners 0 to 2): every lamp
 * is dim (missile_dim_alpha) unless it is the selected one (below 4); that one is bright (missile_bright_alpha) when blend is above 1,
 * else blended from dim by `blend` (verified from the words; roles inferred). */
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
            asm volatile("" ::: "memory");   /* nudge: keep the dim read inside the loop */
            a = (unsigned char)missile_dim_alpha;
            if (selected < 4 && selected == i) {
                if (1.0f < blend) {
                    c.a = *(volatile unsigned char *)&missile_bright_alpha;
                    goto store;
                }
                a = (int)((float)missile_dim_alpha + blend * (float)(missile_bright_alpha - missile_dim_alpha));
            }
            c.a = a;
        store:
            *(Rgba *)(missile_spinners[i] + 4) = c;
        }
    }
}
