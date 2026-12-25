/* player_chase_run 0x194d10: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the matrix
 * rows and the new position use vec3_from_floats, the nine vector stores and the step words are in the
 * statement order whose float registers come out as the original's, &up goes through a pointer (so up.y stores as
 * 4(v1)), the steering body sits in one if so both exits share the epilogue's return 1).
 * Runs the player along a spline camera's stick
 * frame: faces him along it (flat), then, when steering is on, steps him
 * sideways by the stick (or the pad's left / right) and turns him. */
#include "path.h"
#include "screenfx.h"
#include "camera_actor.h"
#include "chase.h"
#include "player.h"
#include "input.h"

OWN(0x410134, int chase_stick_steering);   /* path.h names it; the original reaches it gp-relative */
OWN(0x410138, int stick_frame_side);       /* screenfx.h names it; gp-relative in the original */

int player_chase_run(Actor *actor, int buttons)
{
    RwMatrix m;
    RwV3d flat, dir, up;
    RwV3d *upp;
    float *up_row, *fwd_row;
    RwV3d *pos;
    float side, step, turn;

    camera_refocus = 0;
    matrix_identity(&m);
    /* the original loads the frame direction once per field and stores the nine
     * vector words in this statement order only (verified: another order of the
     * same stores comes out rotated by two words) */
    flat.x = stick_frame.direction.x;
    stick_frame.direction.y = 0.0f;
    dir.x = stick_frame.direction.x;
    flat.y = stick_frame.direction.y;
    flat.z = stick_frame.direction.z;
    dir.y = stick_frame.direction.y;
    dir.z = stick_frame.direction.z;
    up.x = stick_frame.direction.y;
    /* up.y goes through a pointer so the original's `addiu v1,sp,96` plus
     * `swc1 $f20,4(v1)` come out, not a store folded to 100(sp) (verified) */
    upp = &up;
    upp->y = 1.0f;
    up.z = stick_frame.direction.y;

    actor_face_direction(&m, &dir, &up);

    vec3_from_floats(&actor->right, &m.right.x);
    up_row = &m.up.x;
    fwd_row = &m.at.x;
    vec3_from_floats(&actor->up, up_row);
    vec3_from_floats(&actor->forward, fwd_row);

    /* one shared `return 1` block: the original's steering-off branch jumps to
     * the epilogue's `addiu v0,zero,1`, and only one of the two words exists */
    if (chase_stick_steering) {
        /* the pad words are read off one built base (0x34fdc0 + 0x120, + 0x100),
         * so they are this record's members, not the header's flat pad_stick_x */
        side = (float)pad_ports[0].analog[2] * 0.0078125f;
        if (stick_frame_side != 1)
            side = -side;
        if (pad_ports[0].analog[2] == 0) {
            if (pad_ports[0].buttons & PAD_CHASE_RIGHT) {
                side = stick_frame_side == 1 ? -1.0f : 1.0f;
            } else if (pad_ports[0].buttons & PAD_CHASE_LEFT) {
                side = stick_frame_side == 1 ? 1.0f : -1.0f;
            }
        }
        /* this order of the step words is the one whose float registers come out
         * as the original's ($f1 direction.z, $f3 dir.y; verified) */
        step = side * 0.05f;
        turn = side * 170.0f;
        dir.y = 0.0f;
        dir.x = stick_frame.direction.z * step;
        dir.y = step * dir.y;
        dir.z = -stick_frame.direction.x * step;
        /* the first attach test's else arm holds &actor->pos itself, so the
         * original's `addiu s1,s0,144` sits in the jal's delay slot; y and z are
         * then stored through that pointer and x off the actor (verified) */
        dir.x = dir.x + (actor->attach ? actor_target_position(actor->attach) : &actor->pos)->x;
        pos = &actor->pos;
        dir.y = (actor->attach ? actor_target_position(actor->attach) : pos)->y;
        dir.z = dir.z + (actor->attach ? actor_target_position(actor->attach) : pos)->z;
        vec3_from_floats(&actor->pos, &dir.x);
        actor->flags |= ACTOR_MOVED;
        if (turn != 0.0f)
            actor_rotate_y(actor, (int)turn);
    }
    return 1;
}
