/* camera_reset 0x1a0490: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Puts the camera back to the state a level starts in.
 * Clears its eye (verified: +0x00..0x08), its shake step (+0xe0), its eye-offset distance and the three
 * words at +0x20..0x28, marks it section -1 and shaking enabled, and gives it a 60 degree view window with
 * aspect 1.4285715 (= 0x3fb6db6e, verified) through camera_set_view_window; then the view matrix is set to
 * the identity and camera_update_eye_offset rebuilds its translation (verified: the identity store into the
 * 16 floats at +0x80, then the tail call). The words at +0x20..0x28, +0xc4 and +0xcc are unnamed pads in
 * include/camera.h (open). */
#include "camera.h"

void camera_reset(Camera *camera)
{
    camera->shake_step = 0.0f;
    camera->eye.x = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.z = 0.0f;
    camera->shake_enabled = 1;
    camera->section = -1;
    camera_set_view_window(camera, 0, 60.0f, 60.0f, 1.4285715f);
    *(int *)((char *)camera + 0xcc) = 0;
    camera->eye_offset_distance = 0.0f;
    *(int *)((char *)camera + 0x20) = 0;
    *(int *)((char *)camera + 0x24) = 0;
    *(int *)((char *)camera + 0x28) = 0;
    matrix_identity((RwMatrix *)&camera->view[0][0]);
    camera_update_eye_offset(camera);
}
