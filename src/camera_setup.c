/* camera_setup 0x110630: applies a scene camera's settings to the game camera when it is activated: follow target, clip planes, fog, view window, start position (and, for classes 'E' / 'F', the nearest spline point), blend and shake. A disabled camera (state 2) does nothing. */
#include "camera_scene.h"
#include "gameplay.h"
/* the camera actor, as a macro so the function keeps the original's 0x80-byte frame */
#define actor (&camera->actor)

void camera_setup(CameraActor *camera)
{
    CameraWords *w = &camera->words;
    Actor *target;
    RwV3d p;
    RwV3d *from;

    w->word42 = 0.0f;
    w->word41 = 0;
    if (w->state == 2)
        return;
    target = actor_by_decl_index(w->target_decl);
    if (!target)
        target = controlled_actor;
    else if (w->follow_mode == 2 || w->follow_mode == 3)
        target = controlled_actor;
    camera_set_follow_target(target);
    if (camera_scene_suspended)
        return;
    camera_set_far(&game_camera, w->far_distance);
    camera_set_near(&game_camera, 0.05f);   /* the original tests class 'C' (0x43) first; both arms use 0.05 (verified) */
    fog_set_colour(w->fog_colour);
    fog_set_range(w->fog_near, w->fog_far);
    fog_enabled = w->fog_colour != 0;
    camera_set_word_30(&game_camera, w->distance);
    if (w->has_start) {
        p = w->start_pos;
        actor->pos = p;
        actor->flags |= ACTOR_MOVED;
    }
    if ((unsigned int)(w->class_id - 0x45) < 2) {   /* 'E' and 'F' */
        if (w->has_start) {
            from = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        } else {
            from = target->attach ? actor_target_position(target->attach) : &target->pos;
        }
        camera_spline_start = path_spline_nearest_point_index(from, w->spline, &p);
        actor->pos = p;
        actor->flags |= ACTOR_MOVED;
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
