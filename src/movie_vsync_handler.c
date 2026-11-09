/* movie_vsync_handler 0x157788: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * the movie player's vsync INTC handler (returns 0) (verified: disassembly; the
 * roles are inferred). Reads the GS CSR's FIELD bit (bit 13, at 0x12001000) into movie_vsync_word_d4. While the player is
 * running (movie_vsync_enabled) it counts the vsync, waits for the VIF1/GIF to be idle (dma_wait_vif1_gif_idle(1, 0),
 * whose result it keeps in movie_vsync_word_d8) and, when idle, takes the next decoded frame from the queue: with none ready it
 * counts a missed frame, calls EIntr and returns. Otherwise it sets the GS half offset for the field (the draw
 * environment at 0x2dc130 for field 1, 0x2dc040 for field 0, as uncached addresses) and, for field 0 with the
 * frame in state 2 (ready), swaps the double buffer to 0, waits for idle, sends the frame's top-field packet
 * (frame + 0x40) on DMA channel 2 and sets state 1; for field 1 with state 1, swaps to 1, sends the bottom-field
 * packet (frame + 0x26740), clears the state and sets movie_frame_release_pending for
 * movie_vblank_end_handler. Every other path ends with `sync; ei`. The original's v0 is free after the sceDmaSend
 * call (the constant 1 it stores next is in v0), which only a void sceDmaSend gives (verified: the match; dma.h
 * declares it void since 2026-11-09). */
#include "movie.h"
#include "movie_queue.h"
#include "dma.h"

OWN(0x40f9c8, volatile int movie_vsync_enabled);
OWN(0x40f9cc, volatile int movie_vsync_count);
OWN(0x40f9d0, volatile int movie_frame_release_pending);
OWN(0x40f9d4, volatile int movie_vsync_word_d4);   /* the GS CSR FIELD bit read at the start of each vsync (verified; the header calls it open) */
OWN(0x40f9d8, volatile int movie_vsync_word_d8);   /* what dma_wait_vif1_gif_idle returned (inferred) */

#define GS_CSR (*(volatile unsigned long *)0x12001000)

int movie_vsync_handler(void)
{
    SceDmaChan *channel = sceDmaGetChan(2);
    MovieFrameRecord *frame;
    int state;

    movie_vsync_word_d4 = (int)((GS_CSR >> 13) & 1);
    if (movie_vsync_enabled) {
        movie_vsync_count++;
        movie_vsync_word_d8 = dma_wait_vif1_gif_idle(1, 0);
        if (movie_vsync_word_d8 == 0) {
            frame = movie_frame_queue_get_read_slot(&movie_frame_queue);
            if (frame == 0) {
                movie_missed_frames++;
                EIntr();
                return 0;
            }
            sceGsSetHalfOffset((void *)((((unsigned int)((movie_vsync_word_d4 & 1) ? movie_gs_dbuff + 0x150 : movie_gs_dbuff + 0x60)) & 0x0fffffff) | 0x20000000), 2048, 2048, movie_vsync_word_d4 ^ 1);
            if (movie_vsync_word_d4 == 0 && frame->state == 2) {
                sceGsSwapDBuff(movie_gs_dbuff, 0);
                dma_wait_vif1_gif_idle(0, 0);
                sceDmaSend(channel, (char *)frame + 0x40);
                frame->state = 1;
            } else if (movie_vsync_word_d4 == 1 && (state = frame->state) == 1) {
                sceGsSwapDBuff(movie_gs_dbuff, 1);
                dma_wait_vif1_gif_idle(0, 0);
                sceDmaSend(channel, (char *)frame + 0x26740);
                frame->state = 0;
                movie_frame_release_pending = state;
            }
        }
    }
    __asm__ volatile("sync\n\tei");
    return 0;
}
