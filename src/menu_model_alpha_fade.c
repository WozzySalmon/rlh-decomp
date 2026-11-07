/* menu_model_alpha_fade 0x169f68: sets the ten colour entries of a HUD
 * object: with fade >= 0 their second byte is `fade`; with fade < 0 it
 * follows the first byte, which the objects 0x169 and 0x16a first set to
 * 0x40 (entry 0 to 0xff); the alpha is `alpha` (verified; roles open). */
#include "screen.h"

void menu_model_alpha_fade(int index, int fade, unsigned char alpha)
{
    MenuModel *model = hud_object(index);
    int special = (unsigned int)(index - 0x169) < 2;
    int i;

    for (i = 0; i < 10; i++) {
        MenuModelColour *colour = &model->colours[i];

        if (fade >= 0) {
            colour->fade_to = fade;
        } else {
            if (special) {
                if (i == 0)
                    model->colours[0].fade_from = 0xff;
                else
                    colour->fade_from = 0x40;
            }
            colour->fade_to = colour->fade_from;
        }
        colour->alpha = alpha;
    }
}
