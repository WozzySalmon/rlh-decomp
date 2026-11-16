/* menu_model_alpha_fade 0x169f68: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the loop
 * indexes colour entries on the model itself, and the fade test is written negative with the single store as its
 * else, so the store fills the annulling branch's delay slot).
 * Sets the ten colour entries of a HUD object: with fade >= 0 their second byte is `fade`; with
 * fade < 0 it follows the first byte, which the objects 0x169 and 0x16a first set to 0x40 (entry 0 to
 * 0xff); the alpha is `alpha` (verified; roles open). */
#include "screen.h"

void menu_model_alpha_fade(int index, int fade, unsigned char alpha)
{
    MenuModel *model = hud_object(index);
    int special = (unsigned int)(index - 0x169) < 2;
    int i;

    for (i = 0; i < 10; i++) {
        if (fade < 0) {
            if (special) {
                if (i == 0)
                    model->colours[0].fade_from = 0xff;
                else
                    model->colours[i].fade_from = 0x40;
            }
            model->colours[i].fade_to = model->colours[i].fade_from;
        } else {
            model->colours[i].fade_to = fade;
        }
        model->colours[i].alpha = alpha;
    }
}
