/* movie_restore_graphics 0x1589e0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * If a movie was set up (movie_active, a gp-relative word of this file): frees the two subtitle fonts when subtitles
 * are on, restores the scratchpad, then (unless mode is 2) the VIF1/GIF DMA state and a GS reset, then frees the movie
 * buffers, restores RenderWare's sky device, reinstalls the vblank handler and clears the flag; returns 1 (0 when no
 * movie was active). Verified: disassembly; the roles inferred. */
#include "movie.h"
#include "card.h"
#include "scratchpad.h"
#include "engine_init.h"

OWN(0x40fa00, int movie_active);

int movie_restore_graphics(int mode)
{
    if (movie_active) {
        if (screen05_toggle) {
            movie_subtitle_font_free(0);
            movie_subtitle_font_free(1);
        }
        movie_restore_scratchpad();
        if (mode != 2) {
            dma_restore_vif1_gif_state();
            sceDmaReset(1);
            FlushCache(0);
            dma_wait_vif1_gif_idle(0, 0);
            sceGsSyncV(0);
            sceGsResetGraph(0, 1, 2, 1);
        }
        FlushCache(0);
        dma_wait_vif1_gif_idle(0, 0);
        sceGsSyncV(0);
        movie_free_buffers(mode);
        rwsky_device_restore_after_movie();
        rw_sky2_texcache_flush();
        FlushCache(0);
        dma_wait_vif1_gif_idle(0, 0);
        sceGsSyncV(0);
        vblank_handler_install();
        movie_active = 0;
        return 1;
    }
    return 0;
}
