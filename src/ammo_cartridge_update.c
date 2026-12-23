/* ammo_cartridge_update 0x14f850: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the new
 * position is copied to the actor by an inline helper).
 * A spent cartridge falls under gravity,
 * bounces on its floor height (the first bounce plays its sound, 0.35 of
 * the speed kept), spins about X, and is deleted at its third floor hit. A
 * negative bounce counter is a delay that counts up first. */
#include "ammo.h"
#include "attach.h"
#include "gameplay.h"
#include "actor.h"


static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void inc_vec3(RwV3d *dst, RwV3d *v)
{
    dst->x += v->x;
    dst->y += v->y;
    dst->z += v->z;
}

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
        copy_vec3(&actor->pos, &p);
        actor->flags |= ACTOR_MOVED;
        actor_spin_x(actor, (int)(r->spin * 2048.0f / 360.0f));
    } else {
        r->bounces = r->bounces + 1;
    }
}
