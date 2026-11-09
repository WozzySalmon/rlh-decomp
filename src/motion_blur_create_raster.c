/* motion_blur_create_raster 0x1ba760: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Clears the blur state (28 bytes at motion_blur) and a stack rect, takes the view's raster (+96) size into rect's width and height, destroys an earlier raster if one is set (never, after the clear: the original tests it anyway), creates a raster (RwRasterCreate(0, 0, 0, 133)), makes it a sub-raster of the view's with rect, prints "Error creating raster" or "Error subrastering" (destroying the raster) on a failure and returns 0, else builds the quad and returns 1 (verified). */
#include "screenfx.h"
#include "level.h"
#include "renderware.h"
#include "system.h"

int motion_blur_create_raster(void *view)
{
    MotionBlur *blur = &motion_blur;
    int rect[4];
    RwRaster *camera_raster;
    void *raster;

    memset(blur, 0, 28);
    memset(rect, 0, 16);
    camera_raster = *(RwRaster **)((char *)view + 96);
    rect[2] = camera_raster->width;
    rect[3] = camera_raster->height;
    if (blur->raster)
        motion_blur_destroy_raster();
    raster = RwRasterCreate(0, 0, 0, 133);
    blur->raster = raster;
    if (raster) {
        if (RwRasterSubRaster(raster, *(void **)((char *)view + 96), rect) == 0) {
            printf("Error subrastering\n");
            RwRasterDestroy(blur->raster);
            blur->raster = 0;
            return 0;
        }
    } else {
        printf("Error creating raster\n");
        return 0;
    }
    motion_blur_build_quad(view, rect);
    return 1;
}
