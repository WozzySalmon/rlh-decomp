/* creature_look_around 0x11a110: state 0x29's update (looking around, as
 * the Brute does): with the type record's sight ranges set to 8 and 4 for
 * the call, searches for a target; with none it idles (clip 1) and
 * fidgets, with one within 2.0 and of type 1 it attacks it, else turns
 * towards it. Restores the ranges; always returns 0. */
#include "creature.h"

Actor *actor_find_target(Creature *creature, int cls, Actor *prefer, int flag, float angle, float range);   /* 0x196048 */

int creature_look_around(Creature *creature)
{
    unsigned int saved_sight, saved_near;
    Actor *found;
    RwV3d *p, *q;
    int clip;

    creature->ai_flags = 0;
    saved_sight = creature->armor->field_1c;
    saved_near = creature->armor->field_14;
    creature->route_goal = 0;
    creature->armor->field_1c = 4;
    creature->armor->field_14 = 8;
    found = actor_find_target(creature, 3, 0, ACTOR_FIELD(creature->link->actor, int, 0x14), creature->armor->field_20, 1000.4f);
    if (found) {
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        q = found->attach ? actor_target_position(found->attach) : &found->pos;
        if (vec3_distance(p, q) <= 2.0f && found->type == 1)
            creature_attack_target(creature, found);
        else
            actor_look_at_actor((Actor *)creature, found, 10.0f);
    } else {
        clip = creature->anim->clip;
        if (clip != 1) {
            if (!(creature->flags & ACTOR_CLIP_ONCE))
                actor_start_clip((Actor *)creature, 1, 17);
        } else if (creature->watched == 0 && actor_clip_frame((Actor *)creature) == clip) {
            clip = creature_pick_idle_fidget(creature, creature_idle_fidget_clips);
            if (clip)
                actor_start_clip((Actor *)creature, clip, 18);
        }
    }
    creature->armor->field_1c = saved_sight;
    creature->armor->field_14 = saved_near;
    return 0;
}
