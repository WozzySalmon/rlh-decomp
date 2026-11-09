/* capture_destroy 0x18a9e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Destroys the screen capture's camera and raster, each only if set, and clears their globals (verified). */
#include "renderware.h"

void capture_destroy(void)
{
    if (capture_camera != 0) {
        RwCameraDestroy(capture_camera);
        capture_camera = 0;
    }
    if (capture_raster != 0) {
        RwRasterDestroy(capture_raster);
        capture_raster = 0;
    }
}
