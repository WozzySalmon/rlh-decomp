/* missile_heading_lamps 0x171b60: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 53 words, original 52; the original stores the blend value and the dim level through one shared `sb` that the blend arm falls into, the bright arm storing its own; ours keeps `a` a byte and so masks the blend value with `andi 0xff` before that store, and the branches' targets move by that word). The bright level is read through a volatile byte view, as in missile_lock_lamps, which keeps its load in its own arm; the bright arm jumps past the shared store. Sets the alpha of the missile HUD's three heading lamps (missile_spinners 0 to 2): every lamp
 * is dim (missile_dim_alpha) unless it is the selected one (below 4); that one is bright (missile_bright_alpha) when blend is above 1,
 * else blended from dim by `blend` (verified from the words; roles inferred). */
#include "hud.h"

OWN(0x40fe58, int missile_dim_alpha);   /* hud.h names it */

typedef struct { unsigned char r, g, b, a; } Rgba;
void missile_heading_lamps(int selected, float blend)
{
    int i;
    Rgba c;
    unsigned char a;

    for (i = 0; i < 3; i++) {
        if (missile_spinners[i]) {
            c = *(Rgba *)(missile_spinners[i] + 4);
            if (selected < 4 && selected == i) {
                if (1.0f < blend) {
                    c.a = *(volatile unsigned char *)&missile_bright_alpha;
                    goto store;
                }
                a = (int)((float)missile_dim_alpha + blend * (float)(missile_bright_alpha - missile_dim_alpha));
            } else
                a = missile_dim_alpha;
            c.a = a;
        store:
            *(Rgba *)(missile_spinners[i] + 4) = c;
        }
    }
}
