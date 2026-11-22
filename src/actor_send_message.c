/* actor_send_message 0x18fc40: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 158 words, original 158;
 * in the aim/look case, two pairs of the final six vector stores are swapped (pos.x/o->x and pos.z/pos.y)).
 * Delivers a message to an actor: its kind's
 * handler (Actor.message) first, unless the actor is deleted, and if the
 * handler leaves it unanswered a set of generic messages every actor
 * answers (voice-over, sound, state query, centre point, health percentage,
 * flags, view cone). Roles of the message numbers are inferred, the logic
 * verified. The game's own file defines it with no return value: the early
 * exits set no v0 and the switch's cases leave v0 to whatever they computed
 * (the original's epilogue never writes it); no caller uses a result
 * (2026-11-20: include/actor.h declares it void too, which gives its callers
 * the original's registers after the call). */
#include "actor_update.h"
#include "system.h"
#include "timer.h"
#include "cone.h"

/* The messages are named in include/actor.h. */
#define CENTRE_JOINT       0x447

void actor_send_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    int *out = (int *)data;
    int *answer = (int *)reply;
    int r;

    if (!actor->message)
        return;
    if (!(actor->flags & 1)) {
        r = actor->message(actor, sender, message, data, reply);
        if (r)
            return;
    }
    switch (message) {
    case MSG_VOICE_OVER:
        voice_over_play(data, 0, actor);
        return;
    case MSG_PLAY_SOUND:
        actor_play_sound(*out, actor, 0, 0.0f, 0.0f, 0);
        return;
    case MSG_QUERY_STATE:
        actor_query_state(actor, out);
        return;
    case MSG_HEALTH_BELOW:
        *answer = (unsigned int)fptoui((float)ACTOR_HEALTH(actor) / (float)ACTOR_ARMOR(actor)->max_health * 100.0f) < (unsigned int)*out;
        return;
    case MSG_HEALTH_ATTACKED:
        *answer = actor_attacked_by_type(actor, *out);
        return;
    case MSG_AIM_POINT:
    case MSG_LOOK_POINT: {
        /* The original works the centre through three vectors on the stack:
         * the axis copied out of a joint's matrix or the actor's up row, the
         * axis scaled by half the height, and the sum with the base position,
         * which it also copies to a dead fourth use (the stores after the
         * write to *data). */
        RwV3d pos;
        RwV3d offset;
        RwV3d axis;
        RwV3d *base;
        RwV3d *up;
        RwV3d *o;
        float ux;
        float half;

        r = actor_joint_world_position(actor, CENTRE_JOINT, (RwV3d *)out);
        if (r)
            return;
        if (actor->attach)
            base = actor_target_position(actor->attach);
        else
            base = &actor->pos;
        /* nudge: reusing ux for height allocates ux to $f1 for the up.x load below */
        ux = actor->height;
        half = ux * 0.5f;
        /* nudge: writing axis in both arms lets GCC cross-jump the y/z copies while reloading axis below */
        if (actor->attach) {
            RwMatrix *m = path_point_position(actor->attach);
            ux = m->up.x;
            axis.x = ux;
            up = &m->up;
            axis.y = up->y;
            axis.z = up->z;
        } else {
            ux = actor->up.x;
            axis.x = ux;
            up = &actor->up;
            axis.y = up->y;
            axis.z = up->z;
        }
        {
            float sx = half * axis.x;
            float sy = half * axis.y;
            float sz = half * axis.z;

            offset.x = sx;
            offset.y = sy;
            offset.z = sz;
            o = (RwV3d *)out;
            {
                float x = base->x + sx;
                float y = base->y + sy;
                float z = base->z + sz;

                /* nudge: this store order matches the original's $f0-$f5 allocation and load/add schedule */
                o->z = z;
                pos.x = x;
                o->x = x;
                o->y = y;
                pos.z = z;
                pos.y = y;
            }
        }
        return;
    }
    case MSG_NOT_FLAG:
        *out = !((actor->flags >> 3) & 1);
        return;
    case MSG_CAN_TURN:
        *out = 1;
        return;
    case MSG_SHIELD:
    case MSG_IS_DOWN:
        *out = 0;
        return;
    case MSG_IN_VIEW:
        *answer = 0;
        if (actor_in_view_cone(sender, actor, (float)data, 0))
            *answer = 1;
        return;
    }
}
