/* player_chase_run 0x194d10: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the matrix
 * rows use player_weapon_attach's inline copy helper, the nine vector stores and the step words are in the
 * statement order whose float registers come out as the original's, &up goes through a pointer (so up.y stores as
 * 4(v1)), the steering body sits in one if so both exits share the epilogue's return 1, y and z are stored through
 * &actor->pos and x off the actor, and a volatile read keeps the original's dir.z reload).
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

/* the matrix rows are copied by an inlined helper, the same source idiom as
 * player_weapon_attach (verified: it gives the original's row block, one 12-byte
 * copy at a time, reads interleaved with the stores) */
static __inline__ void weapon_axis_copy(RwV3d *to, float *from)
{
    to->x = from[0];
    to->y = from[1];
    to->z = from[2];
}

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
    flat.x = stick_frames[0].direction.x;
    stick_frames[0].direction.y = 0.0f;
    dir.x = stick_frames[0].direction.x;
    flat.y = stick_frames[0].direction.y;
    flat.z = stick_frames[0].direction.z;
    dir.y = stick_frames[0].direction.y;
    dir.z = stick_frames[0].direction.z;
    up.x = stick_frames[0].direction.y;
    /* up.y goes through a pointer so the original's `addiu v1,sp,96` plus
     * `swc1 $f20,4(v1)` come out, not a store folded to 100(sp) (verified) */
    upp = &up;
    upp->y = 1.0f;
    up.z = stick_frames[0].direction.y;

    actor_face_direction(&m, &dir, &up);

    weapon_axis_copy(&actor->right, &m.right.x);
    up_row = &m.up.x;
    fwd_row = &m.at.x;
    weapon_axis_copy(&actor->up, up_row);
    weapon_axis_copy(&actor->forward, fwd_row);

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
        dir.x = stick_frames[0].direction.z * step;
        dir.y = step * dir.y;
        dir.z = -stick_frames[0].direction.x * step;
        /* the first attach test's else arm holds &actor->pos itself, so the
         * original's `addiu s1,s0,144` sits in the jal's delay slot; y and z are
         * then stored through that pointer and x off the actor (verified) */
        dir.x = dir.x + (actor->attach ? actor_target_position(actor->attach) : &actor->pos)->x;
        pos = &actor->pos;
        dir.y = (actor->attach ? actor_target_position(actor->attach) : pos)->y;
        dir.z = dir.z + (actor->attach ? actor_target_position(actor->attach) : pos)->z;
        actor->pos.x = dir.x;
        pos->y = dir.y;
        /* nudge: the original writes dir.z back to its slot and reloads it here
         * (`swc1 $f0,88(sp)` then `lwc1 $f0,88(sp)`); the volatile read keeps
         * that reload, and reads the same value the plain store wrote */
        pos->z = *(volatile float *)&dir.z;
        actor->flags |= ACTOR_MOVED;
        if (turn != 0.0f)
            actor_rotate_y(actor, (int)turn);
    }
    return 1;
}
