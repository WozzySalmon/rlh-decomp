/* camera_rotation 0x1a0538: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The view's 3x3 part transposed into a matrix's x, y and z words; the fourth word of each row is not written
 * (verified; sound_listener_from_camera reads them). */
#include "sound.h"
#include "camera.h"

void camera_rotation(void *camera_in, RwMatrix *out)
{
    Camera *camera = camera_in;

    out->right.x = camera->view[0][0];
    out->up.x = camera->view[0][1];
    out->at.x = camera->view[0][2];
    out->right.y = camera->view[1][0];
    out->up.y = camera->view[1][1];
    out->at.y = camera->view[1][2];
    out->right.z = camera->view[2][0];
    out->up.z = camera->view[2][1];
    out->at.z = camera->view[2][2];
}
