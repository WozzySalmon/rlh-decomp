/* movie_decode_loop 0x163aa0: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 189 words, original 192 (the last 3 are the exported range's tail: the 2-word stub movie_mpeg_error_callback at 0x163d98 and padding); the original loads the loop constants 0xfffffff (s1) and 0x20000000 (s3) before it sets the loop counter 3 (s2), ours sets the counter first).
 * The decode thread's main loop (verified: disassembly; the reading is inferred). Until sceMpegIsEnd or a stop
 * request (state 1, which makes the result -1): waits for a free slot in the frame queue (yielding), has Sony's
 * library decode the next picture into it, and on the picture with frame count 0 uploads the picture to every frame
 * buffer (two movie_frame_upload_and_draw calls each, the packets kept in a stack array) and, with subtitles on
 * (screen05_toggle), allocates the 16 KB subtitle packet buffer. With subtitles on it then clears that buffer and
 * builds, for the current movie time (movie_timer_delta since the clock last noted), the subtitle packet
 * (movie_draw_subtitle) followed by four DMA packs that call it, one for each upload packet. Queues the frame and
 * yields. At the end resets the decoder and returns 1, or -1 if stopped.
 * movie_frame_upload_and_draw returns the packet it built (verified: the result is stored). */
#include "movie.h"
#include "movie_timer.h"
#include "card.h"
#include "cutscene.h"
#include "mem.h"
#include "sce_dma_pack.h"
#include "ipu.h"

int movie_decode_loop(MovieMpeg *mpeg)
{
    SceDmaPack pack;
    unsigned int packets[4];
    unsigned long long elapsed;
    int result = 1;
    int n = 0;
    int i;
    int j;
    char *slot;
    int width;
    int height;

    for (;;) {
        if (sceMpegIsEnd(mpeg))
            break;
        elapsed = movie_clock_last;
        elapsed = movie_timer_delta(&elapsed);
        if (movie_state_get(mpeg) == 1) {
            result = -1;
            break;
        }
        while ((slot = movie_frame_queue_get_write_slot(&movie_frame_queue)) == 0)
            thread_yield();
        sceMpegGetPicture(mpeg, slot, 1620);
        if (mpeg->field_08 == 0) {
            width = *(int *)mpeg;
            height = *((int *)mpeg + 1);
            for (i = 0; i < movie_frame_queue.capacity; i++) {
                packets[n++] = movie_frame_upload_and_draw(
                    (unsigned int)movie_frame_queue.records + i * 0x4ce40 + 64,
                    (unsigned char *)movie_frame_queue.images + i * 0x195000, 0, width, height);
                packets[n++] = movie_frame_upload_and_draw(
                    (unsigned int)movie_frame_queue.records + i * 0x4ce40 + 0x26740,
                    (unsigned char *)movie_frame_queue.images + i * 0x195000, 1, width, height);
            }
            if (screen05_toggle) {
                mem_layer_push(1, 0);
                movie_subtitle_packet = mem_alloc_aligned_tracked(16, 16384);
                mem_layer_pop(1);
            } else {
                movie_subtitle_packet = 0;
            }
        }
        if (screen05_toggle) {
            memset(movie_subtitle_packet, 0, 16384);
            if (screen05_toggle) {
                sce_dma_pack_init(&pack, (void *)(((unsigned int)movie_subtitle_packet & 0xfffffff) | 0x20000000));
                sce_dma_pack_reset(&pack);
                sce_dma_pack_open_ret(&pack, 0, 0, 0);
                movie_draw_subtitle(elapsed, (int *)&pack);
                sce_dma_pack_close_tag(&pack);
                for (j = 3; j >= 0; j--) {
                    sce_dma_pack_init(&pack, (void *)((packets[3 - j] & 0xfffffff) | 0x20000000));
                    sce_dma_pack_reset(&pack);
                    sce_dma_pack_open_call(&pack, movie_subtitle_packet, 0, 0, 0);
                    sce_dma_pack_open_end(&pack, 0, 0, 0);
                    sce_dma_pack_close_tag(&pack);
                }
            }
        }
        movie_frame_queue_push(&movie_frame_queue);
        thread_yield();
    }
    sceMpegReset(mpeg);
    return result;
}
