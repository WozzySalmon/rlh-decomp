/* creature_idle_update 0x117768: byte for byte the original's (match_check.py: MATCH, 2026-11-23).
 * The idle state's update. Clears ai_flags' low nine bits; with override_state set it goes to
 * CREATURE_STATE_ACTIONS (remembering the old one); a non-leader of a formation goes to
 * CREATURE_STATE_FORMATION; else it looks for an attack target, and with none follows its route goal
 * (CREATURE_STATE_ROUTE when a route starts, CREATURE_STATE_GO_TO_GOAL when it walks to the goal point),
 * and in CREATURE_STATE_IDLE, CREATURE_STATE_GUARD_INACTIVE and CREATURE_STATE_GUARD_READY plays the
 * idle clips (inferred). */
#include "creature.h"

#define D(type, off) (*(type *)(data + (off)))   /* a field of the data block at +0x168 */

void creature_idle_update(Creature *creature)
{
    char *data = (char *)creature + 0x168;   /* the original works from the data block's address */
    Actor *home;
    int clip14, clip;   /* two locals: state-14 clip in a0, state-13 clip in s2 across the call */
    int fidget;   /* the fidget call's result: kept in v0, not in clip's register */
    RwV3d *mt;
    int none;   /* the original keeps -1 in a saved register across the route calls */

    home = D(struct CreatureLink *, 0xe4)->actor;   /* link, the creature's +0x24c */
    D(unsigned int, 0xd0) &= 0xfffffe00;   /* ai_flags */
    if (D(int, 0x4c))   /* override_state */ {
        int old = creature->state;
        creature->state = CREATURE_STATE_ACTIONS;
        creature->prev_state = old;
        return;
    }
    if (D(int, 0xc8) >= 0 && !formation_is_leader(creature)) {
        creature->state = CREATURE_STATE_FORMATION;
        return;
    }
    if (D(int, 0x24) == -2)
        D(int, 0x24) = -1;
    if (!creature_find_attack_target(creature)) {
        none = -1;
        if (D(int, 0x24) != none) {
            if (actor_route_to_node((Actor *)creature, D(int, 0x24))) {
                creature->state = CREATURE_STATE_ROUTE;
                return;
            }
            if (creature->route_goal) {
                creature->route_node = 0;
                mt = &creature->move_target;
                /* member by member, as the original (lwc1/swc1) */
                creature->move_target.x = creature->route_goal->x;
                mt->y = creature->route_goal->y;
                mt->z = creature->route_goal->z;
                if (actor_follow_route_to_point((Actor *)creature, &creature->move_target)) {
                    creature->state = CREATURE_STATE_GO_TO_GOAL;
                    return;
                }
            }
            D(int, 0x24) = none;
        }
        switch ((unsigned int)creature->state) {
        case CREATURE_STATE_GUARD_READY:
            creature_set_clip(creature, 169, 17);
            break;
        case CREATURE_STATE_GUARD_INACTIVE:
            creature->route_goal = 0;
            clip14 = creature->anim->clip;
            if (clip14 != 20) {
                if (clip14 != 176) {
                    if (!(creature->flags & ACTOR_CLIP_ONCE))
                        actor_start_clip((Actor *)creature, 176, 18);
                } else if (actor_clip_done((Actor *)creature)) {
                    actor_start_clip((Actor *)creature, 20, 81);
                }
            }
            break;
        case CREATURE_STATE_IDLE:
            creature->route_goal = 0;
            clip = creature->anim->clip;
            if (clip != 1) {
                if (!(creature->flags & ACTOR_CLIP_ONCE))
                    actor_start_clip((Actor *)creature, 1, 17);
            } else if (!D(Actor *, 0x70) && actor_clip_frame((Actor *)creature) == clip) {
                fidget = creature_pick_idle_fidget(creature, creature_idle_fidget_clips);
                if (fidget)
                    actor_start_clip((Actor *)creature, fidget, 18);
            }
            break;
        }
    } else {
        if (!(home->flags2 & 0x1f))
            D(int, 0x24) = -1;
    }
}
