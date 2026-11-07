/* player_chase_run 0x194d10: runs the player along a spline camera's stick
 * frame: faces him along it (flat), then, when steering is on, steps him
 * sideways by the stick (or the pad's left / right) and turns him. */
#include "path.h"
#include "screenfx.h"
#include "camera_actor.h"
#include "chase.h"
void actor_rotate_y(Actor *actor, int steps);   /* 0x110040 */

int player_chase_run(Actor *actor)
{
    RwMatrix m;
    RwV3d dir, up;
    float side, step, turn;
    RwV3d *p;
    StickFrame *frame;

    camera_refocus = 0;
    matrix_identity(&m);
    frame = &stick_frames[0];
    frame->direction.y = 0.0f;
    dir.x = frame->direction.x;
    dir.y = frame->direction.y;
    dir.z = frame->direction.z;
    up.x = frame->direction.y;
    up.y = 1.0f;
    up.z = frame->direction.y;
    actor_face_direction(&m, &dir, &up);
    actor->right = m.right;
    actor->body_pos = m.up;   /* +0x70, the second row (the Actor field named for its other use) */
    actor->forward = m.at;
    if (!chase_stick_steering)
        return 1;
    side = (float)pad_stick_x * 0.0078125f;
    if (stick_frame_side != 1)
        side = -side;
    if (pad_stick_x == 0) {
        if (pad_buttons & PAD_CHASE_RIGHT) {
            side = stick_frame_side != 1 ? 1.0f : -1.0f;
        } else if (pad_buttons & PAD_CHASE_LEFT) {
            side = stick_frame_side == 1 ? 1.0f : -1.0f;
        }
    }
    step = side * 0.05f;
    turn = side * 170.0f;
    dir.y = 0.0f;
    dir.z = -frame->direction.x * step;
    dir.x = frame->direction.z * step;
    dir.y = step * dir.y;
    p = &actor->pos;
    if (actor->attach)
        p = actor_target_position(actor->attach);
    dir.x = dir.x + p->x;
    p = &actor->pos;
    if (actor->attach)
        p = actor_target_position(actor->attach);
    dir.y = p->y;
    p = &actor->pos;
    if (actor->attach)
        p = actor_target_position(actor->attach);
    dir.z = dir.z + p->z;
    actor->pos.x = dir.x;
    actor->pos.y = dir.y;
    actor->pos.z = dir.z;
    actor->flags |= ACTOR_MOVED;
    if (turn != 0.0f)
        actor_rotate_y(actor, (int)turn);
    return 1;
}
