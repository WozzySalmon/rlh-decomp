/* movie_setup_graphics 0x158388: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Sets the screen up for a movie of the given mode (0, 1 or 2; verified: disassembly, roles inferred) and returns 1;
 * returns 0 at once when a movie is already set up (movie_active, a gp-relative word of this file). Stops the vblank
 * handler, saves the scratchpad, allocates the movie buffers, then per mode resets the GS and fills the screen,
 * builds the double-buffer environment (movie_gs_dbuff) with its two clear records and a clear colour, works out the
 * display base from the GS display register, and when subtitles are on (subtitles_on) loads the two subtitle
 * fonts, consfont.fnt and test.fnt. */
#include "movie.h"
#include "card.h"
#include "file.h"
#include "mem.h"
#include "save.h"
#include "scratchpad.h"
#include "engine_init.h"
#include "stream.h"
#include "movie_timer.h"

OWN(0x40fa00, int movie_active);
OWN(0x40fa04, int movie_mode);   /* the mode movie_setup_graphics was given (0, 1 or 2; inferred) */

typedef struct DbRegs {
    char disp[0x50];         /* +0x00 the two display environments (inferred: sceGsDBuff) */
    char giftag0[0x10];      /* +0x50 = MovieDbuffView.giftag0 (verified: offset) */
    char draw0_frame[0x10];  /* +0x60 the first draw environment's FRAME_1 and address (inferred) */
    long zbuf1;              /* +0x70 the first draw environment's ZBUF_1; its ZBP places the movie's display base past
                              * the depth buffer (inferred: sceGsDBuff) */
} DbRegs;

#define DB_CLEAR0 (movie_gs_dbuff + 0xe0)    /* the first clear record (inferred) */
#define DB_CLEAR1 (movie_gs_dbuff + 0x1d0)   /* the second clear record (inferred) */

int movie_setup_graphics(int mode)
{
    char path[256];
    int height;
    int font;

    if (movie_active == 0) {
        movie_mode = mode;
        height = 224;
        stream_read_range_wait();
        vblank_handler_remove();
        rwsky_device_suspend_for_movie();
        FlushCache(0);
        dma_wait_vif1_gif_idle(0, 0);
        sceDmaReset(1);
        sceGsSyncV(0);
        movie_save_scratchpad();
        movie_alloc_buffers(mode);
        if (mode == 0) {
            dma_restore_vif1_gif_state();
            sceDmaReset(1);
            FlushCache(0);
            sceGsSyncV(0);
            gs_fill_screen_colour(0, 0, 0, 512, 448);
            sceGsSyncV(0);
            sceGsResetGraph(0, 1, 2, 1);
            FlushCache(0);
            dma_wait_vif1_gif_idle(0, 0);
            sceGsSyncV(0);
            gs_fill_screen_colour(0, 0, 0, 512, 448);
            *(long *)(movie_gs_dbuff + 0x100) = 0x3f80000080000000L;
            *(long *)(movie_gs_dbuff + 0x1f0) = 0x3f80000080000000L;
            sceGsSetDefClear(DB_CLEAR0, 2, 1728, 1936, 640, 224, 0, 0, 0, 0, 0);
            sceGsSetDefClear(DB_CLEAR1, 2, 1728, 1936, 640, 224, 0, 0, 0, 0, 0);
            sceGsSetDefClear2(DB_CLEAR0, 2, 1728, 1936, 640, 224, 0, 0, 0, 0, 0);
            sceGsSetDefClear2(DB_CLEAR1, 2, 1728, 1936, 640, 224, 0, 0, 0, 0, 0);
            sceGsSetDefDBuff(movie_gs_dbuff, 0, 640, 224, 1, 58, 1);
        } else if (mode == 2) {
            sceDmaReset(1);
            height = 448;
            gs_fill_screen_colour(0, 0, 0, 512, 448);
            *(long *)(movie_gs_dbuff + 0x100) = 0;
            *(long *)(movie_gs_dbuff + 0x1f0) = 0;
            sceGsSetDefClear(DB_CLEAR0, 2, 1728, 1936, 640, 448, 0, 0, 0, 0, 0);
            sceGsSetDefClear(DB_CLEAR1, 2, 1728, 1936, 640, 448, 0, 0, 0, 0, 0);
            sceGsSetDefClear2(DB_CLEAR0, 2, 1728, 1936, 640, 448, 0, 0, 0, 0, 0);
            sceGsSetDefClear2(DB_CLEAR1, 2, 1728, 1936, 640, 448, 0, 0, 0, 0, 0);
            sceGsSetDefDBuff(movie_gs_dbuff, 0, 640, 448, 1, 58, 1);
        } else if (mode == 1) {
            gs_fill_screen_colour(0, 0, 0, 512, 448);
            sceGsSyncV(0);
            sceGsResetGraph(0, 1, 2, 1);
            gs_fill_screen_colour(0, 0, 0, 512, 448);
            sceGsSetDefDBuff(movie_gs_dbuff, 0, 640, 224, 1, 58, 1);
            *(long *)(movie_gs_dbuff + 0x100) = 0x3f80000000000000L;
            *(long *)(movie_gs_dbuff + 0x1f0) = 0x3f80000000000000L;
            sceGsSetDefClear(DB_CLEAR0, 2, 1728, 1936, 640, 224, 0, 0, 0, 0, 0);
            sceGsSetDefClear(DB_CLEAR1, 2, 1728, 1936, 640, 224, 0, 0, 0, 0, 0);
            sceGsSetDefClear2(DB_CLEAR0, 2, 1728, 1936, 640, 224, 0, 0, 0, 0, 0);
            sceGsSetDefClear2(DB_CLEAR1, 2, 1728, 1936, 640, 224, 0, 0, 0, 0, 0);
        }
        FlushCache(0);
        dma_wait_vif1_gif_idle(0, 0);
        sceGsSyncV(0);
        movie_display_base = (int)(((DbRegs *)movie_gs_dbuff)->zbuf1 & 0x1ff) + ((height * 1280) >> 13);
        movie_display_base = movie_display_base * 32 + 8960;
        movie_timer_update();
        if (subtitles_on) {
            font = movie_subtitle_init(movie_display_base, 640, height, 1);
            cdrom_path_build("consfont.fnt", path);
            {
                int fd = file_open_read(path, 1);

                mem_layer_push(1, 0);
                movie_font_buffer = mem_alloc_aligned_tracked(16, file_length_from_handle(fd));
                mem_layer_pop(1);
                file_close(fd);
            }
            file_load_into_buffer(movie_font_buffer, path, 0);
            font = movie_subtitle_font_load(movie_font_buffer, 0, 182, font);
            mem_free_tracked(movie_font_buffer);
            cdrom_path_build("test.fnt", path);
            {
                int fd = file_open_read(path, 1);

                mem_layer_push(1, 0);
                movie_font_buffer = mem_alloc_aligned_tracked(16, file_length_from_handle(fd));
                mem_layer_pop(1);
                file_close(fd);
            }
            file_load_into_buffer(movie_font_buffer, path, 0);
            font = movie_subtitle_font_load(movie_font_buffer, 1, 182, font);
            mem_free_tracked(movie_font_buffer);
        }
        movie_mode = mode;
        movie_active = 1;
        return 1;
    }
    return 0;
}
