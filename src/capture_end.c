/* capture_end 0x18a8c8: With the screen capture's raster set, unlocks it: rw_sky2_texcache_lock_raster's second
 * argument 0 undoes capture_begin's 1 (the pairing is inferred, the call verified). */
#include "renderware.h"

void capture_end(void)
{
    if (screen_capture.raster != 0)
        rw_sky2_texcache_lock_raster(screen_capture.raster, 0);
}
