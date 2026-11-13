/* camera_update_view_matrix 0x1a0098: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Builds the camera's world matrix from its view rows (row 0 is the view's first column negated, row 1 its second
 * as it is, row 2 its third negated, row 3 its fourth negated: camera_look_at and camera_update_eye_offset store
 * the negated right, up, negated at and negated eye there, so the result is right, up, at and eye; verified), the
 * fourth word of each row 0, 0, 0 and 1, and transforms the RenderWare camera's frame by it; a running shake
 * (the clock at +0xe0 above 0) gives the view offset first. */
#include "camera.h"
#include "renderware.h"
#include "light.h"

OWN(0x410244, void *game_view);

void camera_update_view_matrix(Camera *camera)
{
    float view[4][4];
    RwMatrix matrix;
    RwFrame *frame;

    if (camera->shake_step > 0.0f)
        camera_shake_apply(camera);
    view[0][3] = 0.0f;
    view[1][3] = 0.0f;
    view[2][3] = 0.0f;
    view[0][0] = -camera->view[0][0];
    view[0][1] = -camera->view[1][0];
    view[0][2] = -camera->view[2][0];
    view[1][0] = camera->view[0][1];
    view[1][1] = camera->view[1][1];
    view[1][2] = camera->view[2][1];
    view[2][0] = -camera->view[0][2];
    view[2][1] = -camera->view[1][2];
    view[2][2] = -camera->view[2][2];
    view[3][0] = -camera->view[3][0];
    view[3][1] = -camera->view[3][1];
    view[3][2] = -camera->view[3][2];
    view[3][3] = 1.0f;
    /* the original reads the camera's frame here, after the matrix's stores (verified: its `lw 4(v0)`) */
    frame = ((RwCamera *)game_view)->frame;
    frame_set_matrix((RwMatrix *)view, &matrix);
    RwFrameTransform(frame, &matrix, 0);
}
