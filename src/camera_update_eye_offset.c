/* camera_update_eye_offset 0x1a0400: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The view's translation row is the eye negated (matrix_translate onto a zeroed row), then moved back along the
 * view's third column by the eye offset distance. */
#include "camera.h"

void camera_update_eye_offset(Camera *camera)
{
    RwMatrix *view = (RwMatrix *)&camera->view[0][0];
    float d;

    camera->view[3][0] = 0.0f;
    camera->view[3][1] = 0.0f;
    camera->view[3][2] = 0.0f;
    matrix_translate(view, view, -camera->eye.x, -camera->eye.y, -camera->eye.z);
    d = camera->eye_offset_distance;
    camera->view[3][0] -= d * camera->view[0][2];
    camera->view[3][1] -= d * camera->view[1][2];
    camera->view[3][2] -= d * camera->view[2][2];
}
