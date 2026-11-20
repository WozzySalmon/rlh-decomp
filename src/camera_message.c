/* camera_message 0x115770: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 67 words, original 67; three
 * branches go to the shared exit at +0xec where the original's go to an equal block at +0x90; 2026-11-20: was a
 * forced match, its empty asm dropped by the owner's rule of 2026-11-19). The forced match's notes: the message-0
 * and message-1 exits share one return through a goto, whose block an empty asm keeps at its own place, and the
 * release==0 path is its own return.
 * A scene camera's messages. 0 releases it (a
 * camera that is not current goes idle; the current one tracks once more
 * if camera_track left a release pending, then none is current). 1 (set
 * camera) activates it, unless it is current or cinematic mode is 1 and it
 * is neither class 'H' nor word 24; the payload's first float becomes its
 * blend. 2 (clear) sets it idle, clears its flags 5 and 7, mode 2, and
 * reselects. Returns 1 when handled, 0 for other messages. */
#include "camera_actor.h"
#include "trigger.h"

#define CAMERA_CLASS_H 72

OWN(0x40f5dc, CameraActor *scene_camera_current);
OWN(0x40f5e0, CameraActor *scene_camera_release);

int camera_message(CameraActor *camera, int unused, int message, float *payload)
{
    CameraWords *words = &camera->words;
    CameraActor *release;

    if (message == 0) {
        if (scene_camera_current == camera) {
            release = scene_camera_release;
            if (release == 0)
                return 1;
            scene_camera_release = 0;
            camera_track(release);
            words->state = 0;
            scene_camera_current = 0;
        } else {
            words->state = 0;
        }
        goto handled;
    }
    if (message == MSG_STOP) {
        words->state = 0;
        trigger_set(words->flag_a, 0);
        trigger_set(words->flag_out, 0);
        cinematic_mode_set(2);
        camera_reselect();
    handled:
        /* Both gotos are needed for the match: message 0 and message 1 jump here to share this return with the
           message 2 arm, and without the empty asm the three jumps target the last `return 1` instead (3 words
           differ). */
        return 1;
    }
    if (message != MSG_START)
        return 0;
    if (scene_camera_current == camera)
        goto handled;
    if (words->class_id != CAMERA_CLASS_H && words->cinematic == 0 && cinematic_mode_get() == message)
        return 1;
    if (payload != 0)
        words->blend = *payload;
    camera_activate(camera);
    return 1;
}
