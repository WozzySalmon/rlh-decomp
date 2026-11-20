/* container_message 0x100f08: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the VU0
 * blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and the VU0 asm leaves
 * $2 off its clobbers).
 * The forced match's notes: the flattened point copies are the distance's operands
 * (so its fill reads the copies' slots) and the 0x91 branch's reply and return are one local.
 * Message 0x2c (use) opens it when the sender is the right type, it is closed (state 0
 * or 3), the player is idle, the sender is within range (flat) and at the right height, and looking toward it
 * (a 140 degree cone), by container_give or by sending the player its use message; messages 1 and 0x29 give to
 * the controlled actor; 0x91 asks whether the sender is within a cone of the given angle (reply 1). */
#include "container.h"
#include "maths.h"

/* The VU0 distance as this file inlines it (as npc_distance_at_least): the two points in two 16-byte blocks,
 * u_long128 locals (maths.h) filled through a float pointer to the first, the second point at pa[4]. GCC can't
 * fold that pointer onto sp, so the stores go through it and the caller's copies are read back from their stack
 * slots, as in the original. */
static __inline__ float container_message_distance(RwV3d *a, RwV3d *b)
{
    u_long128 va, vb;
    float *pa;
    float r;

    pa = (float *)&va;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"((float *)&vb) : "memory");
    return r;
}

int container_message(Actor *actor, Actor *sender, int message, int data, int *reply)
{
    ContainerData *d = CONTAINER_DATA(actor);
    RwV3d pa, pb;          /* the actor's and the sender's position, copied field by field */
    RwV3d pt, t;           /* the same two points flattened (y 0), as the distance takes them; pt is then the cone's */
    RwV3d *a, *b, *p;
    int in_height;
    float dist;

    if (message == 0x2c && d->user_type == sender->type
        && (ACTOR_STATE(actor) == CONTAINER_IDLE || ACTOR_STATE(actor) == CONTAINER_EMPTY)
        && ACTOR_STATE(controlled_actor) == 1) {
        a = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        pa.x = a->x; pa.y = a->y; pa.z = a->z;
        b = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        pb.x = b->x; pb.y = b->y; pb.z = b->z;
        in_height = 0;
        if (pb.y - 0.5f < pa.y && pa.y < pb.y + 1.7f + 0.5f)
            in_height = 1;
        pa.y = 0.0f;
        pb.y = 0.0f;
        pt.x = pa.x; pt.y = pa.y; pt.z = pa.z;
        t.x = pb.x; t.y = pb.y; t.z = pb.z;
        dist = container_message_distance(&pt, &t);   /* flat: the copies' y is 0 */
        if (d->point >= 0)
            p = path_point_by_index(d->point);
        else
            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        /* the point the cone is measured toward: the actor's own, or its path point */
        pt.x = p->x; pt.y = p->y; pt.z = p->z;
        if (d->range == 0.0f)
            return 1;
        if (!(dist <= d->range))
            return 1;
        if (!in_height)
            return 1;
        if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
            return 1;
        if (!actor_point_in_facing_cone(140.0f, sender, &pt, 0))
            return 1;
        if (d->use_message)
            actor_send_message(controlled_actor, actor, d->use_message, 0, 0);
        else
            container_give(actor, sender);
        return 1;
    }
    if (message == 0x29 || message == MSG_START) {
        container_give(actor, controlled_actor);
        return 1;
    }
    if (message != MSG_IN_VIEW)
        return 0;
    *reply = 0;
    if (d->point >= 0)
        p = path_point_by_index(d->point);
    else
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pa.x = p->x; pa.y = p->y; pa.z = p->z;
    {
        int handled = 1;   /* the message is handled either way; the reply says whether the sender is in the cone */

        if (!actor_point_in_facing_cone((float)data, sender, &pa, 0))
            return handled;
        *reply = handled;
        return handled;
    }
}
