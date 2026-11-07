/* creature_flee_or_hold 0x119310: the behaviour of a creature that keeps
 * its distance from a target. Looks for a target (any direction, within
 * 999.9, flag 1); with none it takes state 13. If the AI record's flags
 * have bit 31 (negative), and the target is nearer than 12 (10 when the
 * creature's message 0x39 answer is under 1.0) it keeps away from it
 * (actor_keep_away, distance from the target's position) and returns; at
 * an answer of 1.0 or more it goes idle first. Otherwise it closes in on
 * the target (radius 1.0, mode 0) and goes idle once that returns
 * nonzero (verified; the answer word is read as the original leaves it). */
#include "creature_update.h"
#include "cone.h"

void creature_flee_or_hold(Creature *creature)
{
    Actor *actor = (Actor *)creature;
    AiInfo *info = ((AiRecord *)creature->link)->info;
    Actor *target;
    RwV3d here, there, *p;
    float answer, range, distance;

    target = actor_find_target(actor, 3, 0, 1, 360.0f, 999.9f);
    if (!target) {
        creature->state = 13;
        return;
    }
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    here.x = p->x; here.y = p->y; here.z = p->z;
    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    there.x = p->x; there.y = p->y; there.z = p->z;
    if ((int)info->flags < 0) {
        distance = vu0_distance(&here, &there);
        actor_send_message(actor, 0, 57, (int)&answer, 0);
        range = 12.0f;
        if (answer < 1.0f)
            range = 10.0f;
        if (distance < range) {
            actor_keep_away(actor, &there, range);
            return;
        }
        if (1.0f <= answer)
            actor_start_idle(actor);
    }
    if (actor_close_in_on_target(actor, target, 1.0f, 0.0f, 0))
        actor_start_idle(actor);
}
