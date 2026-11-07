/* prop_start_turn 0x12d2b8: starts a prop turning to face a heading. The prop's heading now is atan2(x, z) of its flat forward axis in degrees (0 to 360); the target is wrapped to 0..360 and the turn goes the short way round (when they are 180 or more apart the current heading is shifted by 360 so the end angle is on the right side). Stores the target (turn_target), the signed rate (turn_rate, the magnitude at least 1) and the angle to turn from (turn_angle), and sets turning. */
#include "gameplay.h"
#include "attach.h"
#include "camera_actor.h"
#include "system.h"

void prop_start_turn(Actor *actor, float target, float rate)
{
    PropData *p = (PropData *)((char *)actor + 0x168);
    RwV3d *f;
    RwV3d dir;
    float angle, speed;

    f = actor->attach ? &path_point_position(actor->attach)->at : &actor->forward;
    dir.x = f->x;
    dir.y = 0.0f;
    dir.z = f->z;
    camera_vu0_normalize(&dir);
    angle = (float)atan2((double)dir.x, (double)dir.z) * 57.295776f; /* constant is the original's 0x42652ee0 (verified) */
    if (angle < 0.0f)
        angle += 360.0f;
    speed = rate < 0.0f ? -rate : rate;
    if (speed < 1.0f)
        speed = 1.0f;
    while (target < 0.0f)
        target += 360.0f;
    while (360.0f < target)
        target -= 360.0f;
    {
        float diff = target - angle;

        if (diff < 0.0f)
            diff = -diff;
        if (diff < 180.0f) {
            p->turn_rate = angle < target ? speed : -speed;
        } else if (angle < target) {
            p->turn_rate = -speed;
            angle += 360.0f;
        } else {
            p->turn_rate = speed;
            angle -= 360.0f;
        }
    }
    p->turn_target = target;
    p->turn_angle = angle;
    p->turning = 1;
}
