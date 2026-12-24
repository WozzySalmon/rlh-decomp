/* camera_message 0x115770: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is one if /
 * else if chain with each message's return in its own arm).
 * A scene camera's messages. 0 releases it (a camera that is not current goes idle; the current one tracks once more
 * if camera_track left a release pending, then none is current). 1 (set camera) activates it, unless it is current
 * or cinematic mode is 1 and it is neither class 'H' nor word 24; the payload's first float becomes its blend. 2
 * (clear) sets it idle, clears its flags 5 and 7, mode 2, and reselects. Returns 1 when handled, 0 for other
 * messages. */
#include "camera_actor.h"
#include "trigger.h"

#define CAMERA_CLASS_H 72

OWN(0x40f5dc, CameraActor *scene_camera_current);
OWN(0x40f5e0, CameraActor *scene_camera_release);

int camera_message(CameraActor *camera, int unused, int message, float *payload)
{
    CameraWords *words = &camera->words;

    if (message == 0) {
        if (scene_camera_current == camera) {
            if (scene_camera_release != 0) {
                CameraActor *release = scene_camera_release;

                scene_camera_release = 0;
                camera_track(release);
                words->state = 0;
                scene_camera_current = 0;
            }
        } else {
            words->state = 0;
        }
        return 1;
    } else if (message == MSG_STOP) {
        words->state = 0;
        trigger_set(words->flag_a, 0);
        trigger_set(words->flag_out, 0);
        cinematic_mode_set(2);
        camera_reselect();
        return 1;
    } else if (message == MSG_START) {
        if (scene_camera_current != camera) {
            if (words->class_id != CAMERA_CLASS_H && words->cinematic == 0 && cinematic_mode_get() == 1)
                return 1;
            if (payload != 0)
                words->blend = *payload;
            camera_activate(camera);
            return 1;
        }
        return 1;
    } else {
        return 0;
    }
    return 1;
}
