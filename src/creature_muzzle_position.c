/* creature_muzzle_position 0x1195e8: writes the creature's muzzle world
 * position to `out`: types 31, and 28 with model 92, ask their held weapon
 * (message 126) unless `alt`; otherwise a model frame by the type (bone 2
 * for 55 and 56, 3000 then 1001 for 26, 1020 / 1074 for 34, 3001 / 3002
 * by `alt` for the rest) gives it; with no frame it falls back to the
 * creature's own position. Returns 1 when a weapon or frame gave it. */
#include "creature.h"
#include "weapon.h"

int creature_muzzle_position(Creature *creature, int alt, RwV3d *out)
{
    AnimState *anim = creature->anim;
    int type = creature->type;
    void *frame;
    RwV3d *p;

    if (anim) {
        if (type == 55) {
            frame = anim_find_frame_by_id(anim, 2);
        } else if (type == 31 || (type == 28 && ((Actor *)creature)->model == 92)) {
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
        } else if (type == 56) {
            frame = anim_find_frame_by_id(anim, 2);
        } else if (type == 34) {
            frame = anim_find_frame_by_id(anim, alt ? 1020 : 1074);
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
