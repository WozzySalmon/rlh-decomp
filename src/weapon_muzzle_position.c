/* weapon_muzzle_position 0x1452f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * own_position is inlined, the weapon data block is built once for mode_flags, and the second no-frame copy is the
 * out-of-line own0 block).
 * Writes the world position of the
 * weapon's muzzle frame (frame id 8 first when mode_flags is negative,
 * else 2, else 8) to `out` and returns 1. With no animation or model, or
 * no frame, it writes the weapon's own position (its holder's target
 * position when attached) and returns 0. A weapon without actor flag
 * 0x400 gets that own position even with a frame (but still returns 1). */
#include "weapon.h"
#include "actor.h"


/* Inlined at its three call sites, as the original has it (verified: its code writes the position at each one,
 * and the two `return 0` sites share one copy of it). */
static inline void own_position(Weapon *weapon, RwV3d *out)
{
    RwV3d *p;

    if (weapon->actor.attach)
        p = actor_target_position(weapon->actor.attach);
    else
        p = &weapon->actor.pos;
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}

int weapon_muzzle_position(Weapon *weapon, RwV3d *out)
{
    Actor *actor = &weapon->actor;
    int *d = (int *)(ACTOR_DATA(actor));   /* the weapon's data block, built once as the original does; word 7 is
                                            mode_flags (+0x184), tested as a signed word (verified: lw v0,28(a0);
                                            bgez v0) */
    void *frame;

    if (!actor->anim || !actor->model) {
        own_position(weapon, out);
        return 0;
    }
    frame = 0;
    if (d[7] < 0)
        frame = anim_find_frame_by_id(actor->anim, 8);
    if (!frame) {
        frame = anim_find_frame_by_id(actor->anim, 2);
        if (!frame) {
            frame = anim_find_frame_by_id(actor->anim, 8);
            if (!frame)
                goto own0;
        }
    }
    if (!(actor->flags & 0x400))
        own_position(weapon, out);
    else
        frame_world_position(frame, out);
    return 1;

own0:   /* the second `no frame` copy, out of line at the end as the original has it (verified) */
    own_position(weapon, out);
    return 0;
}
