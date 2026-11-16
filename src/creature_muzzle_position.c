/* creature_muzzle_position 0x1195e8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the a3
 * copy of the type is a statement of its own right after the load, not an assignment inside the 31 test, so GCC
 * schedules it into the 55 test's delay slot).
 * Writes the creature's muzzle world position to `out`: types 31, and 28
 * with model 92, ask their held weapon (message 126) unless `alt`;
 * otherwise a model frame by the type (bone 2 for 55 and 56, 3000 then
 * 1001 for 26, 1020 / 1074 for 34, 3001 / 3002 by `alt` for the rest)
 * gives it; with no frame it falls back to the creature's own position.
 * Returns 1 when a weapon or frame gave it. The fallback (the attachment's
 * position, else the creature's own) is written twice, as the original has
 * it: once for the no-animation path and the weapon's, reached by a label,
 * and once for a frame that gave no position. */
#include "creature.h"
#include "weapon.h"

int creature_muzzle_position(Creature *creature, int alt, RwV3d *out)
{
    /* nudge: the original keeps a second copy of the type in a3 for the 26 test. */
    register int t asm("$7");
    int type;
    void *frame;
    RwV3d *p;

    if (creature->anim)
        goto animated;

no_anim:
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    goto store;

animated:
    type = creature->type;
    t = type;   /* own statement: only so does the copy fill the 55 test's delay slot */
    if (type == 55) {
        frame = anim_find_frame_by_id(creature->anim, 2);
    } else if (type == 31 || (type == 28 && ((Actor *)creature)->model == 92)) {
        char *record = ACTOR_DATA(creature);   /* the kind's own record: its weapon at +0x74 */

        if (alt || !*(Actor **)(record + 0x74) || !actor_is_weapon(*(Actor **)(record + 0x74)))
            goto no_anim;
        actor_send_message(*(Actor **)(record + 0x74), (Actor *)creature, 126, (int)out, 0);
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
store:
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    return 0;
}
