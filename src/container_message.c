/* container_message 0x100f08: message 0x2c (use) opens it when the sender is the right type, it is closed (state 0
 * or 3), the player is idle, the sender is within range (flat) and at the right height, and looking toward it
 * (a 140 degree cone), by container_give or by sending the player its use message; messages 1 and 0x29 give to
 * the controlled actor; 0x91 asks whether the sender is within a cone of the given angle (reply 1). */
#include "container.h"
#include "maths.h"

int container_message(Actor *actor, Actor *sender, int message, int data, int *reply)
{
    ContainerData *d = CONTAINER_DATA(actor);

    if (message == 0x2c && d->user_type == sender->type
        && (ACTOR_STATE(actor) == CONTAINER_IDLE || ACTOR_STATE(actor) == CONTAINER_EMPTY)
        && ACTOR_STATE(controlled_actor) == 1) {
        RwV3d *a = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        RwV3d pa, pb, pt;
        RwV3d *b, *p;
        int in_height = 0;
        float dist;

        pa = *a;
        b = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        pb = *b;
        if (pb.y - 0.5f < pa.y && pa.y < pb.y + 1.7f + 0.5f)
            in_height = 1;
        pa.y = 0.0f;
        pb.y = 0.0f;
        dist = vu0_distance(&pa, &pb);
        if (d->point < 0)
            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        else
            p = path_point_by_index(d->point);
        pt = *p;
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
    if (message == 0x29 || message == 1) {
        container_give(actor, controlled_actor);
        return 1;
    }
    if (message != 0x91)
        return 0;
    *reply = 0;
    {
        RwV3d pt, *p;

        if (d->point < 0)
            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        else
            p = path_point_by_index(d->point);
        pt = *p;
        if (!actor_point_in_facing_cone((float)data, sender, &pt, 0))
            return 1;
        *reply = 1;
    }
    return 1;
}
