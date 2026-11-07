/* camera_activate 0x114f80: makes a scene camera the current one: the
 * previous one goes idle (and, unless class 'H', clears its output flag);
 * this one is active (state 1), sets its output flag unless 'H', enters
 * cinematic mode 1 ('H' or word 24) or 2, takes its focus actor, is set up
 * when it has one, and tracks once. A disabled camera (state 2) does
 * nothing. */
#include "camera_actor.h"
#include "screen.h"
#include "trigger.h"

#define CAMERA_CLASS_H 72   /* 'H': walks a spline once (verified) */

void camera_activate(CameraActor *camera)
{
    CameraWords *words = &camera->words;
    CameraActor *previous;

    if (words->state == 2)
        return;
    previous = scene_camera_current;
    if (previous != 0 && previous != camera) {
        previous->words.state = 0;
        if (previous->words.class_id != CAMERA_CLASS_H)
            trigger_set(previous->words.flag_out, 0);
    }
    screen_set_camera_active(words->hud_flag);
    words->state = 1;
    if (words->class_id == CAMERA_CLASS_H) {
        cinematic_mode_set(1);
    } else {
        trigger_set(words->flag_out, 1);
        cinematic_mode_set(words->cinematic ? 1 : 2);
    }
    if (camera_set_focus_actor(&camera->actor))
        camera_setup(camera);
    camera_track(camera);
    scene_camera_current = camera;
}
