/* shield_flash 0x1b9d18: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since each slot field is
 * addressed as slot 0's field plus slot x 20 and the last store is shield_effects[e].active, so the tail keeps one
 * base register and the position base is made before the mult).
 * Starts a flash on the shield effect whose owner is
 * `actor`: the first free slot (up to the effect's flash count) takes the
 * hit position and the three floats, timer 0, and the effect is marked
 * active. Nothing when no effect belongs to the actor or all slots are in use.
 * Each slot field is addressed as the address of slot 0's field plus slot x 20
 * (and the hit point's position likewise) because the original's tail keeps one
 * base register for all five stores; written as SHIELD_FLASH_SLOT(effect,
 * slot)->field the compiler adds 0xc0 to the slot pointer instead and the words
 * move (verified: both forms' words). The stores are in the original's order. */
#include "shield.h"

void shield_flash(Actor *actor, RwV3d *at, float a, float b, float c)
{
    int e = 0;
    unsigned int slot;

    while (e < 4 && shield_effects[e].owner != actor)
        e++;
    if (e == 4)
        return;
    for (slot = 0; slot < shield_effects[e].flash_count; slot++) {
        if (*(int *)((char *)&SHIELD_FLASH_SLOT(&shield_effects[e], 0)->active + slot * sizeof(ShieldFlashSlot)) == 0)
            break;
    }
    if (slot == shield_effects[e].flash_count)
        return;
    *(RwV3d *)((char *)&shield_effects[e].hit_points[0].position + slot * sizeof(ShieldHitPoint)) = *at;
    *(float *)((char *)&SHIELD_FLASH_SLOT(&shield_effects[e], 0)->c + slot * sizeof(ShieldFlashSlot)) = c;
    *(float *)((char *)&SHIELD_FLASH_SLOT(&shield_effects[e], 0)->timer + slot * sizeof(ShieldFlashSlot)) = 0.0f;
    *(float *)((char *)&SHIELD_FLASH_SLOT(&shield_effects[e], 0)->b + slot * sizeof(ShieldFlashSlot)) = b;
    *(float *)((char *)&SHIELD_FLASH_SLOT(&shield_effects[e], 0)->a + slot * sizeof(ShieldFlashSlot)) = a;
    *(int *)((char *)&SHIELD_FLASH_SLOT(&shield_effects[e], 0)->active + slot * sizeof(ShieldFlashSlot)) = 1;
    shield_effects[e].active = 1;
}
