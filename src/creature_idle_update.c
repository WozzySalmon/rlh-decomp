/* creature_idle_update 0x117768: UNCHECKED (match_check.py: NO MATCH, 91 words differ, ours 168 words, original
 * 158; the state-17 arm's call is a tail call (j) in ours where the original calls it (jal) and joins the shared
 * epilogue, and without the pins the mode-18 call's shared arguments are set in each arm (10 words longer);
 * returning creature_set_clip's result would need it declared to return a value (open); 2026-11-20: was a forced
 * match, its two register pins and four empty asms dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the state dispatch is nested ifs whose bodies sit out of line in the order 15, 14, 13, the guard-ready
 * arm has two returns, a0 and a1 already hold the one actor_start_clip(..., 18) call that both mode-18 starts
 * reach, and each call after a return keeps its jal through an empty asm instead of becoming a sibling jump.
 * The idle state's update. Clears ai_flags'
 * low nine bits; with override_state set it goes to CREATURE_STATE_ACTIONS
 * (remembering the old one); a non-leader of a formation goes to
 * CREATURE_STATE_FORMATION; else it looks for an attack target, and with
 * none follows its route goal (CREATURE_STATE_ROUTE when a route starts,
 * CREATURE_STATE_GO_TO_GOAL when it walks to the goal point), and in
 * CREATURE_STATE_IDLE, CREATURE_STATE_GUARD_INACTIVE and
 * CREATURE_STATE_GUARD_READY plays the idle clips (inferred).
 * 2026-11-21: with any local's address taken (no instruction) it is 42 words off: this compiler makes no tail
 * call in a function with an address-taken local or parameter; the plain form is not found yet. */
#include "creature.h"

#define D(type, off) (*(type *)(data + (off)))   /* a field of the data block at +0x168 */

void creature_idle_update(Creature *creature)
{
    char *data = (char *)creature + 0x168;   /* the original works from the data block's address */
    Actor *home;
    Actor *actor;
    int arg;
    unsigned int state;   /* unsigned: the original's switch range test is sltiu */
    int clip14, clip;   /* two locals: the state-14 clip is not kept across a call, the state-13 clip is (the original: a0 vs s2) */
    int fidget;   /* the fidget call's result: the original keeps it in v0, not in the state-13 clip's register */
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
    if (creature_find_attack_target(creature))
        goto attacking;
    none = -1;
    if (D(int, 0x24) != none) {
        if (actor_route_to_node((Actor *)creature, D(int, 0x24))) {
            creature->state = CREATURE_STATE_ROUTE;
            return;
        }
        if (creature->route_goal) {
            creature->route_node = 0;
            mt = &creature->move_target;
            creature->move_target.x = creature->route_goal->x;   /* member by member, as the original (lwc1/swc1) */
            mt->y = creature->route_goal->y;
            mt->z = creature->route_goal->z;
            if (actor_follow_route_to_point((Actor *)creature, &creature->move_target)) {
                creature->state = CREATURE_STATE_GO_TO_GOAL;
                return;
            }
        }
        D(int, 0x24) = none;
    }
    state = creature->state;
    if (state == CREATURE_STATE_GUARD_INACTIVE)
        goto idle14;
    if (state < 15) {
        if (state == CREATURE_STATE_IDLE)
            goto idle13;
        return;
    }
    if (state != CREATURE_STATE_GUARD_READY)
        return;
    creature_set_clip(creature, 169, 17);
    return;
idle14:
    creature->route_goal = 0;
    clip14 = creature->anim->clip;
    if (clip14 == 20)
        return;
    if (clip14 == 176)
        goto idle14_176;
    if (creature->flags & ACTOR_CLIP_ONCE)
        return;
    actor = (Actor *)creature;
    arg = 176;
    goto start18;
idle14_176:
    if (!actor_clip_done((Actor *)creature))
        return;
    actor_start_clip((Actor *)creature, 20, 81);
    return;
idle13:
    creature->route_goal = 0;
    clip = creature->anim->clip;
    if (clip == 1)
        goto idle13_one;
    if (creature->flags & ACTOR_CLIP_ONCE)
        return;
    actor_start_clip((Actor *)creature, 1, 17);
    return;
idle13_one:
    if (D(Actor *, 0x70))   /* watched */
        return;
    if (actor_clip_frame((Actor *)creature) != clip)
        return;
    fidget = creature_pick_idle_fidget(creature, creature_idle_fidget_clips);
    if (!fidget)
        return;
    actor = (Actor *)creature;
    arg = fidget;
start18:
    actor_start_clip(actor, arg, 18);
    return;
attacking:
    if (!(home->flags2 & 0x1f))
        D(int, 0x24) = -1;
}
