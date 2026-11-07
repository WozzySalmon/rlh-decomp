/* npc_engage_unarmed 0x1352a8: an unarmed character's engage state. Finds a target (class 4, 360 degrees, within 999.9; none: state 4). Stuck against a wall (flags2 0x100000) for 3 s it goes idle and to state 4; otherwise the stuck timer is cleared unless flags2 0x20000. Asks itself (message 0x39) for a float: if the target is nearer than 7 (5 when the answer is under 1) it keeps away from it; else it starts idle when the answer is 1 or more and closes in on the target (radius 1), going idle once it has arrived. */
#include "npc.h"
#include "cone.h"
#include "path.h"

void npc_engage_unarmed(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    Actor *target = actor_find_target(actor, 4, 0, 17, 360.0f, 999.9f);
    RwV3d me, there;
    float answer;
    float keep;

    if (target == 0) {
        npc->state = 4;
        return;
    }
    me = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
    there = *(target->attach ? actor_target_position(target->attach) : &target->pos);
    if (actor->flags2 & 0x100000) {
        npc->stuck_timer += FRAME_TIME;
        if (3.0f < npc->stuck_timer) {
            actor_start_idle(actor);
            npc->stuck_timer = 0.0f;
            npc->state = 4;
            return;
        }
    } else if (!(actor->flags2 & 0x20000)) {
        npc->stuck_timer = 0.0f;
    }
    {
        float distance = vu0_distance(&me, &there);

        actor_send_message(actor, 0, 0x39, (int)&answer, 0);
        keep = 7.0f;
        if (answer < 1.0f)
            keep = 5.0f;
        if (distance < keep) {
            actor_keep_away(actor, &there, keep);
            return;
        }
    }
    if (1.0f <= answer)
        actor_start_idle(actor);
    if (actor_close_in_on_target(actor, target, 1.0f, 0.0f, 0))
        actor_start_idle(actor);
}
