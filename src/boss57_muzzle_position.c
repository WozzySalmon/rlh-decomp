/* boss57_muzzle_position 0x107708: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * no-animation and weapon paths share a second copy of the fallback reached by a label, the type and the
 * creature's kind record are read where the original reads them, and out sits in s1 by a pin).
 * The boss's muzzle world position into
 * `out`, as creature_muzzle_position but with only the 31 / 28-model-92
 * (weapon message 126), 26 (frames 3000, 1001) and default (3001 / 3002 by
 * `alt`) cases. Returns 1 when a weapon or frame gave it (verified).
 * The fallback (the attachment's position, else the creature's own) is
 * written twice, as the original has it: once for the no-animation path
 * and the weapon's, reached by a label, and once for a frame that gave no
 * position. */
#include "creature.h"
#include "weapon.h"

int boss57_muzzle_position(Creature *creature, int alt, RwV3d *out)
{
    /* nudge: the original keeps `out` in s1; without the pin the allocator
     * takes it for the weapon-record base this function reads from +0x168. */
    register RwV3d *o asm("$17");
    int type;
    void *frame;
    RwV3d *p;

    o = out;
    if (creature->anim)
        goto animated;

no_anim:
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    goto store;

animated:
    type = creature->type;
    if (type == 31 || (type == 28 && ((Actor *)creature)->model == 92)) {
        char *record = ACTOR_DATA(creature);   /* the kind's own record: its weapon at +0x74 */

        if (alt || !*(Actor **)(record + 0x74) || !actor_is_weapon(*(Actor **)(record + 0x74)))
            goto no_anim;
        actor_send_message(*(Actor **)(record + 0x74), (Actor *)creature, 126, (int)o, 0);
        return 1;
    }
    if (type == 26) {
        frame = anim_find_frame_by_id(creature->anim, 3000);
        if (!frame)
            frame = anim_find_frame_by_id(creature->anim, 1001);
    } else if (alt) {
        frame = anim_find_frame_by_id(creature->anim, 3001);
    } else {
        frame = anim_find_frame_by_id(creature->anim, 3002);
    }
    if (frame) {
        frame_world_position(frame, o);
        return 1;
    }
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
store:
    o->x = p->x;
    o->y = p->y;
    o->z = p->z;
    return 0;
}
