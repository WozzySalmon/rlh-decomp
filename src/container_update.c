/* container_update 0x100c50: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the VU0
 * blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and the VU0 asm leaves
 * $2 off its clobbers).
 * The forced match's notes: the two vector
 * copies written through a pointer (so the stores base off the first slot and b is read back for the second) and
 * the VU0 distance as this file inlines it, its operand addresses in registers and its root through v0.
 * Once its opening clip is done it gives the items (state 2); while closed and its
 * flags allow, a user of the right type triggers container_give when it has no range; and it tells the receiver
 * (message 0x42, with the pending actor or none) when the player enters or leaves its range. */
#include "container.h"
#include "maths.h"

void container_update(Actor *actor)
{
    ContainerData *d = CONTAINER_DATA(actor);
    Actor *pending, *receiver;
    int near;

    if (ACTOR_STATE(actor) == CONTAINER_OPEN)
        return;
    if (ACTOR_STATE(actor) == CONTAINER_OPENING) {
        if (actor_clip_done(actor)) {
            ACTOR_STATE(actor) = CONTAINER_OPEN;
            container_take(actor, d->giver);
        }
    } else if (trigger_get(d->flag_a) && trigger_get(d->flag_b) && !trigger_get(d->flag_blocked)) {
        if (d->range == 0.0f && d->user_type == controlled_actor->type)
            container_give(actor, controlled_actor);
    }
    if (d->receiver_decl == -1 || d->pending_decl == -1)
        return;
    if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
        return;
    pending = actor_by_decl_index(d->pending_decl);
    if (!pending)
        return;
    receiver = actor_by_decl_index(d->receiver_decl);
    near = 1;
    if (d->range != 0.0f) {
        RwV3d a, b, *p;
        RwV3d *q;

        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        a.x = p->x; a.y = p->y; a.z = p->z;
        q = receiver->attach ? actor_target_position(receiver->attach) : &receiver->pos;
        b.x = q->x; b.y = q->y; b.z = q->z;
        near = vec3_distance_inline(&a, &b) <= d->range;
    }
    if (near == d->near_told)
        return;
    d->near_told = near;
    actor_send_message(receiver, 0, MSG_LOOK_AT, near ? (int)pending : 0, 0);
}
