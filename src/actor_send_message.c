/* actor_send_message 0x18fc40: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the game's file
 * defines it void (no v0 on any path) and the centre case works through three stack vectors with the axis read
 * back at the original's registers; the switch's cases are in its order).
 * Delivers a message to an actor: its kind's
 * handler (Actor.message) first, unless the actor is deleted, and if the
 * handler leaves it unanswered a set of generic messages every actor
 * answers (voice-over, sound, state query, centre point, health percentage,
 * flags, view cone). Roles of the message numbers are inferred, the logic
 * verified. The game's own file defines it with no return value: the early
 * exits set no v0 and the switch's cases leave v0 to whatever they computed
 * (the original's epilogue never writes it), while other files use its
 * result, so include/actor.h keeps the int form and this file's copy of the
 * prototype is renamed out of the way. */
#define actor_send_message actor_send_message_int_proto
#include "actor_update.h"
#include "system.h"
#include "timer.h"
#include "cone.h"
#undef actor_send_message

#define MSG_VOICE_OVER     0x30   /* data = voice-over id */
#define MSG_PLAY_SOUND     0x31   /* *data = sound id */
#define MSG_HEALTH_ATTACKED 0x5c  /* *reply = actor_attacked_by_type(*data) */
#define MSG_SET_ONE        0x6e   /* *data = 1 */
#define MSG_CLEAR          0x6f   /* *data = 0 */
#define MSG_CLEAR_B        0x71   /* *data = 0 */
#define MSG_QUERY_STATE    0x72
#define MSG_CENTRE_A       0x7e   /* the point a joint or the centre of the body: data = RwV3d */
#define MSG_CENTRE_B       0x7f
#define MSG_HEALTH_BELOW   0x81   /* *reply = health percent < *data */
#define MSG_NOT_FLAG       0x84   /* *data = flag 8 clear */
#define MSG_IN_VIEW        0x91   /* data = cone angle as an integer; *reply = in view cone */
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
    case MSG_CENTRE_A:
    case MSG_CENTRE_B: {
        /* The original works the centre through three vectors on the stack:
         * the axis copied out of a joint's matrix or the actor's up row, the
         * axis scaled by half the height, and the sum with the base position,
         * which it also copies to a dead fourth use (the stores after the
         * write to *data). The axis goes through memory and is read back for
         * the scaling; the sum's components are computed into floats.
         * Nudges below: this compiler has to be kept from forwarding the
         * stores into the reads and from choosing other float registers
         * (caller-saved, with no call between their set and last use). */
        RwV3d pos;
        RwV3d offset;
        RwV3d axis;
        RwV3d *base;
        RwV3d *o;
        float *p;
        register float ax asm("$f1");    /* nudge: the axis's first word crosses the arm */
        register float mx asm("$f4");    /* nudge: the scaled axis, in the original's registers */
        register float my asm("$f5");    /* nudge: as above */
        register float mz asm("$f2");    /* nudge: as above */
        register float tx asm("$f0");    /* nudge: the sum's three components */
        register float ty asm("$f1");    /* nudge: as above */
        register float tz asm("$f3");    /* nudge: as above */
        float half;

        r = actor_joint_world_position(actor, CENTRE_JOINT, (RwV3d *)out);
        if (r)
            return;
        if (actor->attach)
            base = actor_target_position(actor->attach);
        else
            base = &actor->pos;
        half = actor->height * 0.5f;
        if (actor->attach) {
            p = (float *)((char *)path_point_position(actor->attach) + 0x10);
            ax = p[0];
        } else {
            ax = actor->up.x;
            p = &actor->up.x;
        }
        axis.x = ax;
        axis.y = p[1];
        axis.z = p[2];
        asm volatile("" ::: "memory");   /* nudge: the axis is read back from its slots */
        mx = half * axis.x;
        my = half * axis.y;
        mz = half * axis.z;
        offset.x = mx;
        offset.y = my;
        offset.z = mz;
        o = (RwV3d *)out;
        tx = base->x;
        ty = base->y;
        tz = base->z;
        tx += offset.x;
        ty += offset.y;
        tz += offset.z;
        asm volatile("" : "+f"(tx), "+f"(ty), "+f"(tz));   /* nudge: keeps the three registers */
        o->z = tz;
        asm volatile("" ::: "memory");   /* nudge: the three centre stores stay in this order */
        o->x = tx;
        asm volatile("" ::: "memory");   /* nudge: as above */
        o->y = ty;
        pos.x = tx;
        pos.y = ty;
        pos.z = tz;
        return;
    }
    case MSG_NOT_FLAG:
        *out = !((actor->flags >> 3) & 1);
        return;
    case MSG_SET_ONE:
        *out = 1;
        return;
    case MSG_CLEAR:
    case MSG_CLEAR_B:
        *out = 0;
        return;
    case MSG_IN_VIEW:
        *answer = 0;
        if (actor_in_view_cone((float)data, sender, actor, 0))
            *answer = 1;
        return;
    }
}
