/* capture_get_raster 0x18a8e8: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the capture's camera
 * and raster are one record).
 * The screen capture's raster (verified: its definition is one load of that word). Its callers hand it to
 * RwRenderStateSet, which takes it as an int, hence this return type. */
#include "renderware.h"

int capture_get_raster(void)
{
    return (int)screen_capture.raster;
}
