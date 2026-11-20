/* ammo_cartridge_update 0x14f850: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 99 words, original
 * 99; at the end the new position's x and y are loaded into $f1 and $f2 where the original has $f0 and $f1, and
 * the 2048.0 constant is made after the stores where the original makes it between them (the plain field stores, a
 * struct copy and an inline setter are as far off or further); 2026-11-20: was a forced match, its four register
 * pins and two empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the store base is
 * copied through an empty asm output with the x value as an input, and the two position values and two spin
 * constants are pinned to the original registers, which gives the original instruction order.
 * A spent cartridge falls under gravity,
 * bounces on its floor height (the first bounce plays its sound, 0.35 of
 * the speed kept), spins about X, and is deleted at its third floor hit. A
 * negative bounce counter is a delay that counts up first. */
#include "ammo.h"
#include "attach.h"
#include "gameplay.h"
#include "actor.h"


void ammo_cartridge_update(Cartridge *cartridge)
{
    Actor *actor = &cartridge->actor;
    CartridgeRecord *r = &cartridge->r;
    RwV3d *base;
    RwV3d p;

    if (r->bounces >= 0) {
        r->velocity.y = r->velocity.y - 0.01088889f;   /* gravity per update (verified) */
        base = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        p.x = base->x;
        p.y = base->y;
        p.z = base->z;
        p.x = p.x + r->velocity.x;
        p.y = p.y + r->velocity.y;
        p.z = p.z + r->velocity.z;
        if (p.y < r->floor_height) {
            if (r->bounces == 0 && r->sound != 0)
                actor_play_sound(r->sound, 0, (int)&p, 0.0f, 0.0f, 0);
            if (r->bounces < 2) {
                p.y = r->floor_height;
                r->bounces = r->bounces + 1;
                r->velocity.y = __builtin_fabsf(r->velocity.y) * 0.35f;
            } else {
                actor_delete(actor);
                return;
            }
        }
        {
            RwV3d *pos = &actor->pos;

            actor->pos.x = p.x;
            pos->y = p.y;
            pos->z = p.z;
        }
        actor->flags |= ACTOR_MOVED;
        actor_spin_x(actor, (int)(r->spin * 2048.0f / 360.0f));
    } else {
        r->bounces = r->bounces + 1;
    }
}
