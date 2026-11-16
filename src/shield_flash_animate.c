/* shield_flash_animate 0x1b9b80: advances the flash animation of the shield effects in use: for each effect, each
 * of
 * its flashes whose timer is below its duration has its pair interpolated by the elapsed fraction, from the slot's two
 * start values to 1.038 and 0; a flash whose timer has reached its duration is deactivated. The effect is marked
 * active again while at least one flash animates, cleared at the top, and its atomic is then drawn through the flash
 * overlay. */
#include "shield.h"
#include "overlay.h"

void shield_flash_animate(void)
{
    ShieldEffect *effect;
    ShieldFlashSlot *slot;
    float ratio;
    int i;
    unsigned int j;

    for (i = 0; i < 4; i++) {
        effect = &shield_effects[i];
        if (!effect->active)
            continue;
        effect->active = 0;
        for (j = 0; j < effect->flash_count; j++) {
            slot = SHIELD_FLASH_SLOT(effect, j);
            if (slot->timer < slot->c) {
                ratio = slot->timer / slot->c;
                effect->active = 1;
                effect->hit_points[j].scale = (1.0f - ratio) * slot->a + ratio * 1.038f;
                effect->hit_points[j].alpha = (1.0f - ratio) * slot->b + ratio * 0.0f;
            } else {
                slot->active = 0;
            }
        }
        overlay_atomic_render((RpAtomic *)SHIELD_EFFECT_ATOMIC(effect), (OverlayFlashes *)effect);
    }
}
