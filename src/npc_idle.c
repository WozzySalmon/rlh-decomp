/* npc_idle 0x134848: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the kind's data base
 * is taken once (char *d = ACTOR_DATA(actor)) for the three data-block reads, and the idle clip and the rolled
 * variant share one local).
 * A character's idle step. Not the controlled actor and free to look: look for a target first. Else route
 * to its goal node (NPC_STATE_ROUTE under way); in NPC_STATE_IDLE start the idle clip (mode 0x11) and, at
 * the idle clip's frame 1, maybe play an idle variant once (NPC_STATE_ONE_SHOT, back to NPC_STATE_IDLE). */
#include "npc.h"

void npc_idle(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    char *d = ACTOR_DATA(actor);   /* the data block: arm_state is d+0xb4, route_goal d+0x24, variant_hold d+0x70 */
    int looking = 0;
    int cur, frame, variant;

    if (actor != controlled_actor && *(int *)(d + 0xb4) == 0)
        looking = npc_look_for_target(actor, 0);
    if (looking)
        return;
    if (actor_route_to_node(actor, *(int *)(d + 0x24)))
        npc->state = NPC_STATE_ROUTE;
    if (npc->state != NPC_STATE_IDLE)
        return;
    npc->patrol_target = 0;
    variant = npc_idle_clip(actor);   /* the idle clip; the one local holds it and the variant (it decides the registers) */
    cur = actor->anim->clip;
    if (cur != variant) {
        actor_start_clip(actor, variant, 0x11);
        return;
    }
    if (cur != 1 || *(int *)(d + 0x70) != 0)
        return;
    frame = actor_clip_frame(actor);
    if (frame != cur)
        return;
    variant = npc_roll_idle_variant(actor);
    if (variant == frame)
        return;
    actor_start_clip(actor, variant, 0x12);
    npc->state_return = NPC_STATE_IDLE;
    npc->state = NPC_STATE_ONE_SHOT;
}
