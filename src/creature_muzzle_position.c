/* creature_muzzle_position 0x1195e8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the
 * type's second copy is a long, which GCC keeps apart from the int and emits as the original's a3 copy).
 * Writes the creature's muzzle world position to `out`. Types 31, and 28 with model 92, ask their held weapon
 * (message 126) unless `alt`; otherwise a model frame by the type gives it: bone 2 for 55 and 56, 3000 then 1001
 * for 26, 1020 or 1074 for 34, 3001 or 3002 by `alt` for the rest. With no frame it falls back to the attachment's
 * position, or to the creature's own. Returns 1 when a weapon or a frame gave it.
 * The fallback sits before the type tests because the weapon's arm jumps back into it (`goto fallback`, needed for
 * the match: written out at the arm instead, the function is 8 words longer and no longer matches). The second
 * copy is a `long`, so GCC keeps it apart from the `int` type and emits the original's a3 copy; it is only tested
 * against 26, for which the sign extension to 64 bits changes nothing.
 */
#include "creature.h"
#include "weapon.h"

int creature_muzzle_position(Creature *creature, int alt, RwV3d *out)
{
    long t;   /* the type's second copy, kept apart from the int */
    int type;
    void *frame;
    RwV3d *p;

    if (!creature->anim) {
fallback:
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    } else {
        type = creature->type;
        t = type;   /* a statement of its own: the copy fills the 55 test's delay slot */
        if (type == 55) {
            frame = anim_find_frame_by_id(creature->anim, 2);
        } else if (type == 31 || (type == 28 && ((Actor *)creature)->model == 92)) {
            char *record = ACTOR_DATA(creature);   /* the kind's own record: its weapon at +0x74 */

            if (alt || !*(Actor **)(record + 0x74) || !actor_is_weapon(*(Actor **)(record + 0x74)))
                goto fallback;
            actor_send_message(*(Actor **)(record + 0x74), (Actor *)creature, MSG_AIM_POINT, (int)out, 0);
            return 1;
        } else if (t == 26) {
            frame = anim_find_frame_by_id(creature->anim, 3000);
            if (!frame)
                frame = anim_find_frame_by_id(creature->anim, 1001);
        } else if (type == 56) {
            frame = anim_find_frame_by_id(creature->anim, 2);
        } else if (type == 34) {
            if (alt)
                frame = anim_find_frame_by_id(creature->anim, 1020);
            else
                frame = anim_find_frame_by_id(creature->anim, 1074);
        } else {
            if (alt)
                frame = anim_find_frame_by_id(creature->anim, 3001);
            else
                frame = anim_find_frame_by_id(creature->anim, 3002);
        }
        if (frame) {
            frame_world_position(frame, out);
            return 1;
        }
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    }
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    return 0;
}
