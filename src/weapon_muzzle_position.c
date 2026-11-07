/* weapon_muzzle_position 0x1452f0: writes the world position of the
 * weapon's muzzle frame (frame id 8 first when mode_flags is negative,
 * else 2, else 8) to `out` and returns 1. With no animation or model, or
 * no frame, it writes the weapon's own position (its holder's target
 * position when attached) and returns 0. A weapon without actor flag
 * 0x400 gets that own position even with a frame (but still returns 1). */
#include "weapon.h"

RwV3d *actor_target_position(void *target);   /* 0x1929b8 */

static void own_position(Weapon *weapon, RwV3d *out)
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
    void *frame;

    if (!actor->anim || !actor->model) {
        own_position(weapon, out);
        return 0;
    }
    frame = 0;
    if ((int)weapon->mode_flags < 0)
        frame = anim_find_frame_by_id(actor->anim, 8);
    if (!frame) {
        frame = anim_find_frame_by_id(actor->anim, 2);
        if (!frame) {
            frame = anim_find_frame_by_id(actor->anim, 8);
            if (!frame) {
                own_position(weapon, out);
                return 0;
            }
        }
    }
    if (!(actor->flags & 0x400))
        own_position(weapon, out);
    else
        frame_world_position(frame, out);
    return 1;
}
