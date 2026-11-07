/* actor_turn_toward_point 0x198fe8: turns the actor toward a point (at the actor's own height) at its stats' turn rate; 1 when the turn reaches it. Otherwise, if message 0x6e (the "may play turn clips" query, inferred; the generic answer is 1) is answered non-zero, plays the left (0x11) or right (0x12) turn-in-place clip by the side the point is on (the dot of the negated right axis with the direction), and returns 0. */
#include "npc.h"
#include "attach.h"
#include "camera_actor.h"

#define MSG_ASK_TURN_CLIPS 0x6e

int actor_turn_toward_point(Actor *actor, RwV3d *point, int a2)
{
    RwV3d to, dir, left;
    RwV3d *pos, *axis;
    int answer = 0, clip;

    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    to.x = point->x;
    to.y = pos->y;
    to.z = point->z;
    if (actor_turn_at_rate(actor, &to, a2, ((Npc *)actor)->stats->turn_rate))
        return 1;
    actor_send_message(actor, 0, MSG_ASK_TURN_CLIPS, (int)&answer, 0);
    if (!answer)
        return 0;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    dir.x = to.x - pos->x;
    dir.y = to.y - pos->y;
    dir.z = to.z - pos->z;
    camera_vu0_normalize(&dir);
    axis = actor->attach ? path_point_position(actor->attach) : &actor->right;
    left.x = -axis->x;
    left.y = -axis->y;
    left.z = -axis->z;
    clip = (0.0f <= left.x * dir.x + left.y * dir.y + left.z * dir.z) ? 17 : 18;
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 1);
    return 0;
}
