/* capture_begin 0x18a868: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * With the screen capture's raster set, binds it as render state 1, locks it, then hands it and the view camera's
 * raster to capture_copy_framebuffer, which copies the frame into it (verified from the words; that state 1 is the
 * one effects_draw_particles passes a raster for, and that the camera's +0x60 is its raster, are inferred from
 * renderware.h). Its one caller is actor_draw_pass, with the game's view (0x18e670). */
#include "renderware.h"

void capture_begin(void *camera)
{
    if (screen_capture.raster != 0) {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)screen_capture.raster);
        rw_sky2_texcache_lock_raster(screen_capture.raster, 1);
        capture_copy_framebuffer(screen_capture.raster, ((RwCamera *)camera)->raster);
    }
}
