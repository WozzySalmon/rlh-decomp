/* capture_create 0x18a8f8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)).
 * Makes the screen capture's raster (RwRasterCreate: its first three arguments are the function's own a0-a2 passed
 * on untouched, the fourth is 5; inferred), a frame and a camera; the camera gets the raster at +0x60, the frame,
 * near plane 0.1, far plane 250.0 and a 0.4 x 0.4 view window (verified from the constants); stores the camera at
 * 0x410100 and the raster at 0x410104. Returns 0 on success, 1 on failure (a missing raster, frame or camera;
 * the frame and raster are destroyed again when the camera fails) (verified). */
#include "renderware.h"
#include "light.h"

int capture_create(int a0, int a1, int a2)
{
    void *raster;
    void *frame;
    RwCamera *camera;
    RwV2d window;

    raster = RwRasterCreate(a0, a1, a2, 5);
    if (raster != 0) {
        frame = RwFrameCreate();
        if (frame != 0) {
            camera = RwCameraCreate();
            if (camera != 0) {
                camera->raster = raster;
                rw_object_set_frame(camera, frame);
                RwCameraSetNearClipPlane(camera, 0.1f);
                RwCameraSetFarClipPlane(camera, 250.0f);
                window.y = 0.4f;
                window.x = 0.4f;
                RwCameraSetViewWindow(camera, &window);
                screen_capture.camera = camera;
                DEBUG_STUB();   /* nothing, and yet it keeps the raster's store out of the branch's delay slot,
                                       as the original has it (decomp-permuter, 2026-11-10) */
                screen_capture.raster = raster;
                return 0;
            }
            RwFrameDestroy(frame);
        }
        RwRasterDestroy(raster);
    }
    return 1;
}
