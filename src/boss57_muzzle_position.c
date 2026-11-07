/* boss57_muzzle_position 0x107708: the boss's muzzle world position into
 * `out`, as creature_muzzle_position but with only the 31 / 28-model-92
 * (weapon message 126), 26 (frames 3000, 1001) and default (3001 / 3002 by
 * `alt`) cases. Returns 1 when a weapon or frame gave it (verified). */
#include "creature.h"
#include "weapon.h"

int boss57_muzzle_position(Creature *creature, int alt, RwV3d *out)
{
    AnimState *anim = creature->anim;
    int type = creature->type;
    void *frame;
    RwV3d *p;

    if (anim) {
        if (type == 31 || (type == 28 && ((Actor *)creature)->model == 92)) {
            if (alt)
                goto fallback;
            if (creature->weapon && actor_is_weapon(creature->weapon)) {
                actor_send_message(creature->weapon, (Actor *)creature, 126, (int)out, 0);
                return 1;
            }
            goto fallback;
        } else if (type == 26) {
            frame = anim_find_frame_by_id(anim, 3000);
            if (!frame)
                frame = anim_find_frame_by_id(anim, 1001);
        } else {
            frame = anim_find_frame_by_id(anim, alt ? 3001 : 3002);
        }
        if (frame) {
            frame_world_position(frame, out);
            return 1;
        }
    }
fallback:
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    return 0;
}
