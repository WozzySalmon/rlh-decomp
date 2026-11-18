/* ammo_cartridge_update 0x14f850: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the store base
 * is copied through an empty asm output with the x value as an input, and the two position values and two spin
 * constants are pinned to the original registers, which gives the original instruction order).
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
            RwV3d *tmp;
            RwV3d *dst;
            int moved = ACTOR_MOVED;
            register float x asm("$f0") = p.x;    /* nudge: keep the x value in $f0 */
            register float y asm("$f1") = p.y;    /* nudge: keep the y value in $f1 */
            tmp = &actor->pos;
            /* nudge: dst reads tmp through the tied asm, which emits no instruction and hides the store base. */
            asm("" : "=r"(dst) : "0"(tmp), "f"(x));
            asm("" :: "r"(moved));    /* nudge: place the mask after the position loads */
            actor->pos.x = x;
            dst->y = y;
            dst->z = p.z;
            actor->flags |= moved;
        }
        {
            register float scale asm("$f2") = 2048.0f;    /* nudge: the original's scale constant is in $f2 */
            register float degrees asm("$f1") = 360.0f;   /* nudge: the original's divisor constant is in $f1 */
            actor_spin_x(actor, (int)(r->spin * scale / degrees));
        }
    } else {
        r->bounces = r->bounces + 1;
    }
}
