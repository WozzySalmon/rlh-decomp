/* missile_heading_lamps 0x171b60: UNCHECKED (match_check.py: NO MATCH, 35 words differ, ours 50 words, original 52; the original keeps the bright-alpha read (lui + lbu) in its own block with a jump to the shared store and the dim read in the branch delay slot; ours hoists the bright address out of the loop). Sets the alpha of the missile HUD's three heading lamps (missile_spinners 0 to 2): every lamp
 * is dim (missile_dim_alpha) unless it is the selected one (below 4); that one is bright (missile_bright_alpha) when blend is above 1,
 * else blended from dim by `blend` (verified from the words; roles inferred). */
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
            c.a = (selected < 4 && selected == i) ? ((1.0f < blend) ? missile_bright_alpha : (int)((float)missile_dim_alpha + blend * (float)(missile_bright_alpha - missile_dim_alpha))) : missile_dim_alpha;

            *(Rgba *)(missile_spinners[i] + 4) = c;
        }
    }
}
