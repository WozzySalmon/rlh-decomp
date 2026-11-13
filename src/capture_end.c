/* capture_end 0x18a8c8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * With the screen capture's raster set, unlocks it: rw_sky2_texcache_lock_raster's second argument 0 undoes
 * capture_begin's 1 (the pairing is inferred, the call verified). */
#include "renderware.h"

void capture_end(void)
{
    if (capture_raster != 0)
        rw_sky2_texcache_lock_raster(capture_raster, 0);
}
