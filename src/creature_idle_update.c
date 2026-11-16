/* creature_idle_update 0x117768: the idle state's update. Clears ai_flags'
 * low nine bits; with override_state set it goes to CREATURE_STATE_ACTIONS
 * (remembering the old one); a non-leader of a formation goes to
 * CREATURE_STATE_FORMATION; else it looks for an attack target, and with
 * none follows its route goal (CREATURE_STATE_ROUTE when a route starts,
 * CREATURE_STATE_GO_TO_GOAL when it walks to the goal point), and in
 * CREATURE_STATE_IDLE, CREATURE_STATE_GUARD_INACTIVE and
 * CREATURE_STATE_GUARD_READY plays the idle clips (inferred). */
#include "creature.h"

void creature_idle_update(Creature *creature)
{
    Actor *home = creature->link->actor;
    int state, clip;

    creature->ai_flags &= 0xfffffe00;
    if (creature->override_state) {
        int old = creature->state;
        creature->state = CREATURE_STATE_ACTIONS;
        creature->prev_state = old;
        return;
    }
    if (creature->formation_index >= 0 && !formation_is_leader(creature)) {
        creature->state = CREATURE_STATE_FORMATION;
        return;
    }
    if (creature->field_18c == -2)
        creature->field_18c = -1;
    if (creature_find_attack_target(creature)) {
        if (!(home->flags2 & 0x1f))
            creature->field_18c = -1;
        return;
    }
    if (creature->field_18c != -1) {
        if (actor_route_to_node((Actor *)creature, creature->field_18c)) {
            creature->state = CREATURE_STATE_ROUTE;
            return;
        }
        if (creature->route_goal) {
            creature->move_target = *creature->route_goal;
            creature->route_node = 0;
            if (actor_follow_route_to_point((Actor *)creature, &creature->move_target)) {
                creature->state = CREATURE_STATE_GO_TO_GOAL;
                return;
            }
        }
        creature->field_18c = -1;
    }
    state = creature->state;
    if (state == CREATURE_STATE_GUARD_INACTIVE) {
        creature->route_goal = 0;
        clip = creature->anim->clip;
        if (clip == 20)
            return;
        if (clip == 176) {
            if (actor_clip_done((Actor *)creature))
                actor_start_clip((Actor *)creature, 20, 81);
            return;
        }
        if (creature->flags & ACTOR_CLIP_ONCE)
            return;
        actor_start_clip((Actor *)creature, 176, 18);
    } else if (state == CREATURE_STATE_GUARD_READY) {
        creature_set_clip(creature, 169, 17);
    } else if (state == CREATURE_STATE_IDLE) {
        creature->route_goal = 0;
        clip = creature->anim->clip;
        if (clip == 1) {
            if (creature->watched)
                return;
            if (actor_clip_frame((Actor *)creature) != clip)
                return;
            clip = creature_pick_idle_fidget(creature, creature_idle_fidget_clips);
            if (clip)
                actor_start_clip((Actor *)creature, clip, 18);
        } else if (!(creature->flags & ACTOR_CLIP_ONCE)) {
            actor_start_clip((Actor *)creature, 1, 17);
        }
    }
}
