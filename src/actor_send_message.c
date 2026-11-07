/* actor_send_message 0x18fc40: delivers a message to an actor: its kind's
 * handler (Actor.message) first, unless the actor is deleted, and if the
 * handler leaves it unanswered a set of generic messages every actor
 * answers (voice-over, sound, state query, centre point, health percentage,
 * flags, view cone). Roles of the message numbers are inferred, the logic
 * verified. */
#include "actor_update.h"
#include "system.h"
#include "timer.h"
#include "cone.h"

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

int actor_send_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    int *out = (int *)data;
    int *answer = (int *)reply;
    int r;

    if (!actor->message)
        return 0;
    if (!(actor->flags & 1)) {
        r = actor->message(actor, sender, message, data, reply);
        if (r)
            return r;
    }
    switch (message) {
    case MSG_VOICE_OVER:
        voice_over_play(data, 0, actor);
        return 0;
    case MSG_PLAY_SOUND:
        return actor_play_sound(*out, actor, 0, 0, 0.0f, 0.0f);
    case MSG_QUERY_STATE:
        actor_query_state(actor, out);
        return 0;
    case MSG_HEALTH_ATTACKED:
        *answer = actor_attacked_by_type(actor, *out);
        return *answer;
    case MSG_CENTRE_A:
    case MSG_CENTRE_B: {
        RwV3d *base;
        float *axis;
        float half;

        r = actor_joint_world_position(actor, CENTRE_JOINT, (RwV3d *)out);
        if (r)
            return r;
        base = &actor->pos;
        if (actor->attach)
            base = actor_target_position(actor->attach);
        half = actor->height * 0.5f;
        if (actor->attach)
            axis = (float *)((char *)path_point_position(actor->attach) + 0x10);
        else
            axis = &actor->up.x;
        ((RwV3d *)out)->x = base->x + half * axis[0];
        ((RwV3d *)out)->y = base->y + half * axis[1];
        ((RwV3d *)out)->z = base->z + half * axis[2];
        return 0;
    }
    case MSG_HEALTH_BELOW:
        *answer = (unsigned int)fptoui((float)ACTOR_HEALTH(actor) / (float)ACTOR_ARMOR(actor)->max_health * 100.0f) < (unsigned int)*out;
        return *answer;
    case MSG_NOT_FLAG:
        *out = !((actor->flags >> 3) & 1);
        return 0;
    case MSG_SET_ONE:
        *out = 1;
        return 1;
    case MSG_CLEAR:
    case MSG_CLEAR_B:
        *out = 0;
        return 0;
    case MSG_IN_VIEW:
        *answer = 0;
        if (actor_in_view_cone((float)data, sender, actor, 0))
            *answer = 1;
        return 0;
    }
    return 0;
}
