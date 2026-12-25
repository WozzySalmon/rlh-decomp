/* gs_fill_screen_colour 0x1570c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * draws a sprite over the whole movie screen in one RGB colour (verified:
 * disassembly; roles inferred). Sets the movie double buffer's first GIF tag (movie_gs_dbuff + 0x50: NLOOP 8,
 * EOP, one register, A+D) and its first draw environment (+0x60) for the width and a height in 64-line pages,
 * sends that, then builds a GIF packet on the stack: PRIM 6 (sprite), RGBAQ (r | g << 8 | b << 16), two XYZ2
 * corners (0, 0 and 0xb4002d00), and sends it on DMA channel 2, waiting on the VIF1/GIF before and after. */
#include "movie.h"
#include "dma.h"
#include "scratchpad.h"
#include "sce_dma_pack.h"

/* The parts of the movie double buffer (sceGsDBuff, movie_gs_dbuff) this function touches: its first GIF tag and
 * first draw environment (verified: offsets; the rest is open). */
typedef struct MovieDbuffView {
    char disp[0x50];             /* +0x00 the two display environments (inferred: sceGsDBuff's disp[2]) */
    GifTag giftag0;              /* +0x50 */
    char draw01[0x20];           /* +0x60 the first draw environment (sceGsDrawEnv1) */
    unsigned long draw01_xyoffset;   /* +0x80 the first draw environment's XYOFFSET_1, zeroed after sceGsSetDefDrawEnv
                                      * (inferred: Sony's sceGsDrawEnv1 layout) */
} MovieDbuffView;
#define movie_dbuff (*(MovieDbuffView *)movie_gs_dbuff)

void gs_fill_screen_colour(int r, int g, int b, int width, int height)
{
    GifTag tag = {0, 1, 0, 0, 0, 0, 0, 1, 0xe};   /* 0x1000000000008000, 0xe: copied from the read-only data at 0x3f70c8 */
    SceQword buffer[6];
    SceDmaPack pack;
    SceDmaChan *channel = sceDmaGetChan(2);

    *(SceQword *)&movie_dbuff.giftag0 = 0;
    movie_dbuff.giftag0.nloop = 8;
    movie_dbuff.giftag0.eop = 1;
    movie_dbuff.giftag0.nreg = 1;
    movie_dbuff.giftag0.regs = (movie_dbuff.giftag0.regs & ~0xfUL) | 0xe;
    sceGsSetDefDrawEnv(movie_dbuff.draw01, 0, width, (((height / 2 + 31) / 32) + ((height + 31) / 32)) << 6, 0, 0);
    movie_dbuff.draw01_xyoffset = 0;
    FlushCache(0);
    dma_wait_vif1_gif_idle(0, 0);
    dma_gif_send_packet_wait(&movie_dbuff.giftag0);
    sce_dma_pack_init(&pack, buffer);
    sce_dma_pack_reset(&pack);
    sce_dma_pack_open_end(&pack, 0, 0, 0);
    sce_dma_pack_begin_gif_tag(&pack, *(SceQword *)&tag);
    sce_dma_pack_add_ad(&pack, 0, 6);
    sce_dma_pack_add_ad(&pack, 1, (unsigned long)r | ((unsigned long)g << 8) | ((unsigned long)b << 16));
    sce_dma_pack_add_ad(&pack, 5, 0);
    sce_dma_pack_add_ad(&pack, 5, 0xb4002d00UL);
    sce_dma_pack_end_gif_tag(&pack);
    sce_dma_pack_close_tag(&pack);
    FlushCache(0);
    dma_wait_vif1_gif_idle(0, 0);
    sceDmaSend(channel, pack.tag_start);
    dma_wait_vif1_gif_idle(0, 0);
}
