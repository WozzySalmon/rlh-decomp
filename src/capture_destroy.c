/* capture_destroy 0x18a9e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys the screen capture's camera and raster, each only if set, and clears their globals (verified). */
#include "renderware.h"

void capture_destroy(void)
{
    if (screen_capture.camera != 0) {
        RwCameraDestroy(screen_capture.camera);
        screen_capture.camera = 0;
    }
    if (screen_capture.raster != 0) {
        RwRasterDestroy(screen_capture.raster);
        screen_capture.raster = 0;
    }
}
