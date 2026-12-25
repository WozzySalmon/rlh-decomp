/* actor_send_message 0x18fc40: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the centre is
 * worked out by small vector helpers over three 16-byte vectors, and the sum's helper returns the address it wrote
 * to).
 * Delivers a message to an actor: its kind's handler (Actor.message) first, unless the actor is deleted, and if the
 * handler leaves it unanswered a set of generic messages every actor answers (voice-over, sound, state query, centre
 * point, health percentage, flags, view cone). Roles of the message numbers are inferred, the logic verified. The
 * game's own file defines it with no return value: the early exits set no v0 and the switch's cases leave v0 to
 * whatever they computed (the original's epilogue never writes it); no caller uses a result (2026-11-20:
 * include/actor.h declares it void too, which gives its callers the original's registers after the call). */
#include "actor_update.h"
#include "system.h"
#include "timer.h"
#include "cone.h"

/* The messages are named in include/actor.h. */
#define CENTRE_JOINT       0x447

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* dst = a + b; returns dst. */
static __inline__ RwV3d *add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
    return dst;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *a, float k)
{
    float x = k * a->x;
    float y = k * a->y;
    float z = k * a->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* o = the up axis of the actor's matrix, or of its path point's. */
static __inline__ void actor_up(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->up);
    else
        copy_vec3(o, &a->up);
}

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
        /* the actor's centre: its position and half its height along its up axis */
        PaddedVec centre;
        PaddedVec offset;
        PaddedVec up;
        RwV3d *base;
        float half;

        if (actor_joint_world_position(actor, CENTRE_JOINT, (RwV3d *)data))
            return;
        base = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        half = actor->height * 0.5f;
        actor_up(&up.v, actor);
        scale_vec3(&offset.v, &up.v, half);
        copy_vec3((RwV3d *)data, add_vec3(&centre.v, base, &offset.v));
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
