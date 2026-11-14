/* camera_setup 0x110630: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the follow-mode
 * test is a two-compare goto chain - GCC folds `== 2 || == 3` into a range test - the class 'C' test keeps both of
 * its arms calling camera_set_near, the start position and the spline result are copied with x off the actor and
 * y, z through a pos pointer that the has_start arm sets before the follow test and the target arm sets after it,
 * the spline search is written in both arms of the has_start if (one call, its arguments set in each arm), it takes
 * the camera's distance as a fourth float parameter the header was missing, and camera_lag_distance is this file's
 * own gp-relative data). Applies a scene camera's settings to the game camera when it is activated: follow target,
 * clip planes, fog, view window, start position (and, for classes 'E' / 'F', the nearest spline point), blend and
 * shake. A disabled camera (state 2) does nothing. */
#include "camera_scene.h"
#include "gameplay.h"

/* The squared distance class 'F' stores: this file's own gp-relative word (the
 * original stores it off gp; camera_scene.h gives the address). */
OWN(0x40f5e4, float camera_lag_distance);

void camera_setup(CameraActor *camera)
{
    CameraWords *w = &camera->words;
    Actor *target;
    RwV3d p;
    RwV3d *from;
    RwV3d *pos;

    w->word42 = 0.0f;
    w->word41 = 0;
    if (w->state == 2)
        return;
    target = actor_by_decl_index(w->target_decl);
    /* the two follow modes share one assignment, reached by two compares: GCC
     * folds `== 2 || == 3` into a range test, which the original doesn't have */
    if (target == 0) {
        target = controlled_actor;
        goto have_target;
    }
    if (w->follow_mode == 2)
        goto set_target;
    if (w->follow_mode != 3)
        goto have_target;
set_target:
    target = controlled_actor;
have_target:;
    camera_set_follow_target(target);
    if (camera_scene_suspended)
        return;
    camera_set_far(&game_camera, w->far_distance);
    /* the original tests class 'C' (0x43) first; both arms use 0.05 (verified) */
    if (w->class_id == 'C')
        camera_set_near(&game_camera, 0.05f);
    else
        camera_set_near(&game_camera, 0.05f);
    fog_set_colour(w->fog_colour);
    fog_set_range(w->fog_near, w->fog_far);
    fog_enabled = w->fog_colour != 0;
    camera_set_word_30(&game_camera, w->distance);
    if (w->has_start) {
        pos = &camera->actor.pos;
        p.x = w->start_pos.x;
        p.y = w->start_pos.y;
        p.z = w->start_pos.z;
        /* the original stores x off the actor (144) and y, z through pos (4, 8) */
        camera->actor.pos.x = p.x;
        pos->y = p.y;
        pos->z = p.z;
        camera->actor.flags |= ACTOR_MOVED;
    }
    if ((unsigned int)(w->class_id - 0x45) < 2) {   /* 'E' and 'F' */
        /* pos heads this arm: the original computes the actor's position once and
         * reads it as `from` in the else branch, then again before the copy below */
        if (w->has_start) {
            pos = &camera->actor.pos;
            if (camera->actor.attach)
                from = actor_target_position(camera->actor.attach);
            else
                from = pos;
            camera_spline_start = path_spline_nearest_point_index(from, w->spline, &p, w->distance);
        } else {
            if (target->attach)
                from = actor_target_position(target->attach);
            else
                from = &target->pos;
            pos = &camera->actor.pos;
            camera_spline_start = path_spline_nearest_point_index(from, w->spline, &p, w->distance);
        }
        camera->actor.pos.x = p.x;
        pos->y = p.y;
        pos->z = p.z;
        camera->actor.flags |= ACTOR_MOVED;
    }
    w->blend_used = w->blend;
    /* 0x110838 and 0x110840 are nops on the disc (verified, the ELF);
     * savestates made with PCSX2's widescreen patch load 0.75 into $f30
     * there for camera_set_view_window's patched divide. Not the game. */
    if (w->blend == 0.0f)
        camera_set_view_window(&game_camera, 0, w->view_window, w->view_window, 1.4285715f);
    camera_set_word_38(&game_camera, w->spline);
    camera_set_shake_enabled(&game_camera, w->shake_enabled);
    camera_lag_distance = 0.0f;
}
