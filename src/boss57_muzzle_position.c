/* boss57_muzzle_position 0x107708: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 85 words, original
 * 85; the out pointer and the weapon record's base swap s1 and s2; 2026-11-20: was a forced match, its register
 * pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the fallback keeps the original's two
 * blocks, and out sits in s1 by a pin.
 * The boss's muzzle world position into `out`, as creature_muzzle_position but with only the 31 / 28-model-92
 * (weapon message 126), 26 (frames 3000, 1001) and default (3001 / 3002 by `alt`) cases. Returns 1 when a
 * weapon or frame gave it (verified).
 * The fallback (the attachment's position, else the creature's own) is written three times, as the function
 * reads: for a creature with no animation, for a weapon case with no usable weapon, and for a frame that gave
 * no position. GCC merges the first two into one block, so the code has two, as the original does. */
#include "creature.h"
#include "weapon.h"

int boss57_muzzle_position(Creature *creature, int alt, RwV3d *out)
{
    RwV3d *o;
    int type;
    void *frame;
    RwV3d *p;

    o = out;
    if (!creature->anim) {
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    } else {
        type = creature->type;
        if (type == 31 || (type == 28 && ((Actor *)creature)->model == 92)) {
            /* the kind's own record, whose word at +0x74 is its weapon: read once to test it, once for the
             * message, as the original loads it */
            char *record = ACTOR_DATA(creature);

            if (!alt && *(Actor **)(record + 0x74) && actor_is_weapon(*(Actor **)(record + 0x74))) {
                actor_send_message(*(Actor **)(record + 0x74), (Actor *)creature, MSG_AIM_POINT, (int)o, 0);
                return 1;
            }
            p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        } else {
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
        }
    }
    o->x = p->x;
    o->y = p->y;
    o->z = p->z;
    return 0;
}
