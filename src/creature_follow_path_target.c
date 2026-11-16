/* creature_follow_path_target 0x11c828: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * move-target arm's load/store pairs are held apart by a one-pass do-while and the z pair is one assignment
 * (nudges)).
 * Update of a creature following its target. (inferred: roles; verified: the branches)
 * Target of kind 0x37: follows its path; at the end of the route (route flag 0x40000000 clear) runs to its move target at the
 * radius in word +0x1d0, then idles and goes to CREATURE_STATE_HEAL; with the flag set it goes to
 * CREATURE_STATE_IDLE.
 * Any other target: takes a point (the move target when it has none, the target's attach position when it has one, else its position)
 * and keeps away from it by word +0x1d0, going to CREATURE_STATE_IDLE when the hold-off is done, or at once
 * when the first word of the
 * link's actor is below its health. That pointer is an AiInfo record, not an actor: CreatureLink overlies AiRecord
 * (creature.h), whose +8 is AiInfo, and every creature_ai_table entry's +8 points at the info records (verified: the
 * table's data).
 *
 * The move-target arm reads the point through a pointer into two temporaries, x and z in one and y in the other: that
 * gives the original's registers (x in f1, y in f0, z in f1 again) and its base register for the y and z loads, with
 * the x load folded back to the direct offset. Its two load/store pairs are held apart by a one-pass do-while
 * (inferred from the words; verified: every word). */
#include "creature_update.h"
#include "actor_kind.h"
#include "path.h"

void creature_follow_path_target(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Actor *target;
    char *data = (char *)&creature->template_model;   /* +0x168: the data block; the original addresses +0x1d0 and +0x24c from it */
    RwV3d point;
    RwV3d *source;

    target = creature->target;
    if (target->kind == KIND_REGENERATION_POINT) {
        if (!path_follow_step(self, 0))
            return;
        creature->route_flags &= ~0x20000000u;
        creature->route_node = 0;
        if ((creature->route_flags & 0x40000000) == 0) {
            if (!path_step_run(self, (PathNode *)&creature->move_target, *(float *)(data + 0x68)))
                return;
            actor_start_idle(self);
            creature->state = CREATURE_STATE_HEAL;
            return;
        }
        creature->state = CREATURE_STATE_IDLE;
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
        float f, g;
        RwV3d *mt = &creature->move_target;

        f = mt->x;
        /* nudge: the original stores x, loads y, stores y, loads z, stores z; a plain statement order lets GCC
           hoist the y load above the x store, and the one-pass do-while holds them apart */
        do {
            point.x = f;
            g = mt->y;
        } while (0);
        point.y = g;
        f = point.z = mt->z;    /* nudge: the z load feeds the store and f, as the original's single lwc1 does */
    }
    if ((*(CreatureLink **)(data + 0xe4))->actor->unknown_00 < creature->health) {
        creature->state = CREATURE_STATE_IDLE;
        return;
    }
    if (!actor_keep_away(self, &point, *(float *)(data + 0x68)))
        return;
    creature->state = CREATURE_STATE_IDLE;
}
