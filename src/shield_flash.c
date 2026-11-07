/* shield_flash 0x1b9d18: starts a flash on the shield effect whose owner is
 * `actor`: the first free slot (up to the effect's flash count) takes the
 * hit position and the three floats, timer 0, and the effect is marked
 * active. Nothing when no effect belongs to the actor or all slots are in use. */
#include "shield.h"

void shield_flash(Actor *actor, RwV3d *at, float a, float b, float c)
{
    int e = 0;
    unsigned int slot;
    ShieldEffect *effect;
    ShieldFlashSlot *s;

    if (shield_effects[0].owner != actor) {
        e = 1;
        while (e < 4 && shield_effects[e].owner != actor)
            e++;
    }
    if (e == 4)
        return;
    effect = &shield_effects[e];
    slot = 0;
    if (effect->flash_count != 0 && SHIELD_FLASH_SLOT(effect, 0)->active != 0) {
        slot = 1;
        while (slot < effect->flash_count && SHIELD_FLASH_SLOT(effect, slot)->active != 0)
            slot++;
    }
    if (slot == effect->flash_count)
        return;
    effect->hit_points[slot].position = *at;
    s = SHIELD_FLASH_SLOT(effect, slot);
    s->a = a;
    s->timer = 0.0f;
    s->b = b;
    s->c = c;
    s->active = 1;
    effect->active = 1;
}
