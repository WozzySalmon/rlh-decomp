/* creature_follow_path_target 0x11c828: UNCHECKED (match_check.py: NO MATCH, 32 words differ, ours 73 words, original 74; the move-target arm's copy of the point is scheduled differently: the original copies it apart with other float registers). Update of a creature following its target. (inferred: roles; verified: the branches)
 * Target of kind 0x37: follows its path; at the end of the route (route flag 0x40000000 clear) runs to its move target at the
 * radius in word +0x1d0, then idles and goes to state 0xc; with the flag set it goes to state 0xd.
 * Any other target: takes a point (the move target when it has none, the target's attach position when it has one, else its position)
 * and keeps away from it by word +0x1d0, going to state 0xd when the hold-off is done, or at once when the first word of the
 * link's actor is below its health. */
#include "creature_update.h"
#include "path.h"

void creature_follow_path_target(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *target;
    char *data = (char *)&creature->template_model;   /* +0x168: the data block; the original addresses +0x1d0 and +0x24c from it */
    RwV3d point;
    RwV3d *source;

    target = creature->target;
    if (target->kind == 0x37) {
        if (!path_follow_step(self, 0))
            return;
        creature->route_flags &= ~0x20000000u;
        creature->route_node = 0;
        if ((creature->route_flags & 0x40000000) == 0) {
            if (!path_step_run(self, (PathNode *)&creature->move_target, *(float *)(data + 0x68)))
                return;
            actor_start_idle(self);
            creature->state = 0xc;
            return;
        }
        creature->state = 0xd;
        return;
    }
    if (target) {
        void *attach = ACTOR_FIELD(target, void *, 0xa4);

        if (attach != 0)
            source = actor_target_position(attach);
        else
            source = &target->pos;
        point.x = source->x;
        point.y = source->y;
        point.z = source->z;
    } else {
        point.x = creature->move_target.x;
        point.y = creature->move_target.y;
        point.z = creature->move_target.z;
    }
    if ((*(CreatureLink **)(data + 0xe4))->actor->unknown_00 < creature->health) {
        creature->state = 0xd;
        return;
    }
    if (!actor_keep_away(self, &point, *(float *)(data + 0x68)))
        return;
    creature->state = 0xd;
}
