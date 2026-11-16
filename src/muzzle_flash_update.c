/* muzzle_flash_update 0x14f9e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * per-update step of a muzzle flash actor. The timer (record +0x1c) loses 1/30 s; when it is no longer above 0 the
 * actor is flagged 0xc and so is its linked actor, which is first sent message 2 (verified from the words).
 * Otherwise the weapon's effect actor is moved to the flash's attach point (the position actor_target_position
 * gives for the attach record, else the actor's own) and flagged moved (verified). */
#include "weapon.h"
#include "actor.h"

void muzzle_flash_update(Actor *actor)
{
    MuzzleFlashRecord *r = (MuzzleFlashRecord *)(ACTOR_DATA(actor));
    RwV3d *pos;
    RwV3d p;
    Actor *effect;
    RwV3d *d;

    r->timer = r->timer - 0.033333335f;
    if (r->timer <= 0.0f) {
        actor->flags |= 0xc;
        if (r->linked) {
            actor_send_message(r->linked, r->linked, MSG_STOP, 0, 0);
            r->linked->flags |= 0xc;
        }
    } else {
        if (actor->attach)
            pos = actor_target_position(actor->attach);
        else
            pos = &actor->pos;
        p.x = pos->x;
        p.y = pos->y;
        p.z = pos->z;
        effect = r->weapon->effect_actor;
        if (effect) {
            effect->pos.x = p.x;
            effect->flags |= 0x2000000;
            d = &effect->pos;
            d->y = p.y;
            d->z = p.z;
        }
    }
}
