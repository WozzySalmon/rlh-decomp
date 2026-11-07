/* npc_idle 0x134848: a character's idle step. Not the controlled actor and
 * free to look: look for a target first. Else route to its goal node
 * (state 0x23 under way); in state 4 start the idle clip (mode 0x11) and,
 * at the idle clip's frame 1, maybe play an idle variant once (state 0x12,
 * back to 4). */
#include "npc.h"

void npc_idle(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    int looking = 0;
    int clip, frame, variant;

    if (actor != controlled_actor && npc->arm_state == 0)
        looking = npc_look_for_target(actor, 0);
    if (looking)
        return;
    if (actor_route_to_node(actor, npc->route_goal))
        npc->state = 0x23;
    if (npc->state != 4)
        return;
    npc->patrol_target = 0;
    clip = npc_idle_clip(actor);
    if (actor->anim->clip != clip) {
        actor_start_clip(actor, clip, 0x11);
        return;
    }
    if (clip != 1 || npc->variant_hold != 0)
        return;
    frame = actor_clip_frame(actor);
    if (frame != 1)
        return;
    variant = npc_roll_idle_variant(actor);
    if (variant == frame)
        return;
    actor_start_clip(actor, variant, 0x12);
    npc->state_return = 4;
    npc->state = 0x12;
}
