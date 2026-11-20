/* player_scope_camera_end 0x13cf80: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 118 words, original
 * 118; one loaded float is in f2 where the original has f1, and the multiply that uses it moves; 2026-11-20: was a
 * forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the
 * original's own copies of the three vectors are written out: forward and up are copied member by member into fwd
 * and upv and the call passes the three addresses, the flag resets are in the original's order, and a $f2 pin with
 * an integer clear of forward.y gives its last two stores.
 * Ends the scope view: puts the saved camera, view matrix and view window back,
 * stands the player up facing the saved heading, and resets the shot light and ambient colour. The shape is the
 * original's own (verified by the instruction compare): the flags and the vectors are written in its order, and
 * forward and up are copied member by member into fwd and upv because the original hands actor_place_oriented its
 * own copy of each of the three vectors (this compiler passes a local's address straight through, so the copy the
 * original makes is written out here); the call passes those copies' addresses, which is the same code. */
#include "player.h"
#include "camera_scene.h"
#include "light.h"
#include "weapon.h"

OWN(0x40f738, int scope_view_active);        /* the three the original reads and writes gp-relative */
OWN(0x40f73c, int player_scope_pending_end);
OWN(0x40f740, int player_scope_view_flag);

void player_scope_camera_end(void)
{
    RwV3d forward, up, pos;
    RwV3d fwd, upv;
    RwV3d *at;
    float one;

    if (scope_view_active) {   /* 0x40f738 is the scope view's flag (inferred) */
        camera_place_at_point(&game_camera, &scope_saved_eye);
        matrix_copy(game_camera.view, scope_saved_view);
        camera_set_view_window(&game_camera, 0, default_view_window, default_view_window, 1.4285715f);
        scope_camera_restored = 1;
        forward.x = scope_forward[0];
        forward.y = scope_forward[1];
        forward.z = scope_forward[2];
        scope_view_active = 0;
        player_scope_view_flag = 0;
        up.x = 0.0f;
        one = 1.0f;
        up.y = one;
        up.z = 0.0f;
        *(int *)&forward.y = 0;   /* nudge: the original's clear is an integer store (sw zero), which keeps its copy of scope_forward[1] above */
        at = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
        pos.x = at->x;
        pos.y = at->y;
        pos.z = at->z;
        fwd.x = forward.x;
        fwd.y = forward.y;
        fwd.z = forward.z;
        upv.x = up.x;
        upv.y = up.y;
        upv.z = up.z;
        actor_place_oriented(controlled_actor, &pos, &fwd, &upv);
        if (player_scope_view_flag == 0) {
            light_clear_shot_flag();
            set_ambient_colour(1, 1.0f, 1.0f, 1.0f);
        }
    } else if (player_scope_pending_end) {
        camera_place_at_point(&game_camera, &scope_saved_eye);
        matrix_copy(game_camera.view, scope_saved_view);
        camera_set_view_window(&game_camera, 0, default_view_window, default_view_window, 1.4285715f);
        player_scope_pending_end = 0;
        scope_camera_restored = 1;
    }
}
