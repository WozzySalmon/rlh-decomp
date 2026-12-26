/* motion_blur_destroy_raster 0x1ba848: Destroys the blur raster if there is one and clears the 28-byte state
 * (verified); the original returns whether one existed. */
#include "screenfx.h"
#include "level.h"
#include "renderware.h"
#include "system.h"

int motion_blur_destroy_raster(void)
{
    MotionBlur *blur = &motion_blur;

    if (blur->raster) {
        RwRasterDestroy(blur->raster);
        memset(blur, 0, 28);
        return 1;
    }
    return 0;
}
