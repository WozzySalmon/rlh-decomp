/* camera_shake_apply 0x19fce0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * One update of a running shake. While its clock (camera +0xe0) is within the
 * duration, it gives the RenderWare camera a vertical view offset of -(amplitude * exp(-(log2(e)/decay) * t) *
 * sin(2 pi t / period)), the sine from the boot table, and moves the clock on 1/30; past the duration it clears
 * the offset and the clock and stops the pad's large motor. */
#include "camera.h"
#include "input.h"
#include "maths.h"
#include "renderware.h"
#include "system.h"

OWN(0x410244, void *game_view);

void camera_shake_apply(Camera *camera)
{
    RwV2d offset;
    float decay;
    float angle;

    if (camera->shake_duration < camera->shake_step) {
        camera->shake_step = 0.0f;
        offset.x = 0.0f;
        offset.y = 0.0f;
        RwCameraSetViewOffset(game_view, &offset);
        pad_set_vibration_large(0, 0);
        return;
    }
    decay = expf(-(1.4426950f / camera->shake_decay) * camera->shake_step);
    angle = camera->shake_step * 6.2831855f / camera->shake_period;
    offset.x = 0.0f;
    offset.y = -(camera->shake_amplitude * decay * sin_table[(int)(angle * 2048.0f / 6.2831855f) & TURN_MASK]);
    RwCameraSetViewOffset(game_view, &offset);
    camera->shake_step = camera->shake_step + 0.033333335f;
}
