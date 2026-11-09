/* shadow_create_render_targets 0x1532e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the first 16 bytes of the shadow state, creates its three camera-texture rasters (128 x 128 and two
 * 64 x 64, 32 bits, type 0x505; targets a, c and b in that order) and locks each non-null word of the four
 * (verified from the words; roles inferred). */
#include "shadow.h"
#include "system.h"

void shadow_create_render_targets(void)
{
    void **target;
    int i;

    memset(&shadow_state, 0, 16);
    shadow_state.target_a = RwRasterCreate(128, 128, 32, 1285);
    shadow_state.target_c = RwRasterCreate(64, 64, 32, 1285);
    shadow_state.target_b = RwRasterCreate(64, 64, 32, 1285);
    target = (void **)&shadow_state;
    for (i = 3; i >= 0; i--) {
        if (*target)
            rw_sky2_texcache_lock_raster(*target, 1);
        target++;
    }
}
