/* boss57_muzzle_position 0x107708: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the
 * fallback is an inline helper that each way out returns).
 * The boss's muzzle world position into `out`, as creature_muzzle_position but with
 * only the 31 / 28-model-92 (its weapon answers message 126), 26 (frames 3000, 1001) and default (3001 / 3002 by
 * `alt`) cases. Returns 1 when a weapon or a frame gave it; else 0, with the place of the creature's attachment or its
 * own (verified). */
#include "creature.h"
#include "weapon.h"

/* the place of the creature's attachment, or its own; 0 */
static __inline__ int muzzle_fallback(Creature *creature, RwV3d *out)
{
    RwV3d *place = creature->attach ? actor_target_position(creature->attach) : &creature->pos;

    out->x = place->x;
    out->y = place->y;
    out->z = place->z;
    return 0;
}

int boss57_muzzle_position(Creature *creature, int alt, RwV3d *out)
{
    void *frame;

    if (!creature->anim)
        return muzzle_fallback(creature, out);
    if (creature->type == 31 || (creature->type == 28 && ((Actor *)creature)->model == 92)) {
        /* the kind's own record, whose word at +0x74 is its weapon */
        char *record = ACTOR_DATA(creature);

        if (!alt && *(Actor **)(record + 0x74) && actor_is_weapon(*(Actor **)(record + 0x74))) {
            actor_send_message(*(Actor **)(record + 0x74), (Actor *)creature, MSG_AIM_POINT, (int)out, 0);
            return 1;
        }
        return muzzle_fallback(creature, out);
    }
    if (creature->type == 26) {
        frame = anim_find_frame_by_id(creature->anim, 3000);
        if (!frame)
            frame = anim_find_frame_by_id(creature->anim, 1001);
    } else if (alt) {
        frame = anim_find_frame_by_id(creature->anim, 3001);
    } else {
        frame = anim_find_frame_by_id(creature->anim, 3002);
    }
    if (frame) {
        frame_world_position(frame, out);
        return 1;
    }
    return muzzle_fallback(creature, out);
}
