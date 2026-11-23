/* screenshot_capture_and_save 0x156e58: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Saves the screen as a TGA file (verified: disassembly; roles inferred).
 * It saves the scratchpad, names the file "host:image_%07i.tga" from the screenshot counter, takes two buffers
 * from memory layer 5 (512 x 448 x 4 bytes for the capture, that plus the 18-byte header for the file), and reads
 * the GS frame buffer back one line at a time (sceGsSetDefStoreImage / sceGsExecStoreImage), pausing 100 clock
 * ticks after each line. A time out prints "time out on screen capture." and stops the capture. Then it converts
 * each captured pixel in place to the file's byte order (its word is shifted right a byte at a time, three bytes
 * copied to 2, 1, 0 and alpha 255 to 3), prints the file name, writes the file (file_write_all), frees both
 * buffers, restores the scratchpad, flushes RenderWare's texture cache and counts the screenshot.
 * All three `goto`s are needed for the match. The time out arm sits out of line, behind the jump that starts the
 * conversion (the original's +0x168 jump with `line = 0` in its delay slot, then the arm at +0x170, which jumps
 * back to that jump; verified in the words). So the failure test inside the capture loop reaches it with
 * `goto timed_out`, and the arm returns to the conversion with `goto converted`. Plain C has to put the arm inside
 * the loop, or behind the conversion loop: 63, or 34, of the original's 154 words then differ.
 * The DEBUG_STUB() (an empty `do { } while (0)`) 8-aligns the block after it: the original's nop at +0x164
 * (verified in the words; without one the function is 2 words short).
 */
#include "screenshot.h"
#include "file.h"
#include "mem.h"
#include "movie.h"
#include "scratchpad.h"
#include "system.h"
#include "timer_clock.h"

OWN(0x40f9c4, int screenshot_counter);   /* the number in the next file name (verified) */

void screenshot_capture_and_save(void)
{
    char name[256];
    int line = 0;
    unsigned char *capture;
    unsigned char *file;
    unsigned int *source;
    unsigned char *dst;
    unsigned int deadline;

    scratchpad_save_to_ram();
    sprintf(name, "host:image_%07i.tga", screenshot_counter);
    mem_layer_push(5, 0);
    capture = mem_alloc_aligned_tracked(64, 0xe0000);
    file = mem_alloc_aligned_tracked(64, 0xe0012);
    mem_layer_pop(5);
    dst = file + 18;
    *(TgaHeader *)file = screenshot_tga_header;
    dma_wait_vif1_gif_idle(0, 0);
    do {
        sceGsSetDefStoreImage(screenshot_store_image, 0, 8, 0, 0, line, 512, 1);
        FlushCache(0);
        if (sceGsExecStoreImage(screenshot_store_image, capture + line * 2048) == -1)
            goto timed_out;
        dma_wait_vif1_gif_idle(0, 0);
        deadline = clock_accumulate_elapsed() + 100;
        /* The deadline is tested before the wait loop and again in it, as the original does (the two test
         * sequences at +0x12c and +0x140, verified in the words). */
        if (clock_accumulate_elapsed() < deadline) {
            while (clock_accumulate_elapsed() < deadline)
                ;
        }
        line++;
    } while (line < 448);
    source = (unsigned int *)capture;
    DEBUG_STUB();   /* the alignment nop (see the top of the file) */
converted:
    line = 0;
    goto pixels;
timed_out:
    debug_printf("time out on screen capture.\n");
    source = (unsigned int *)capture;
    goto converted;
pixels:
    do {
        dst[2] = *(unsigned char *)source;
        *source >>= 8;
        dst[1] = *(unsigned char *)source;
        *source >>= 8;
        dst[0] = *(unsigned char *)source;
        *source >>= 8;
        dst[3] = 255;
        source++;
        dst += 4;
        line++;
    } while (line <= 0x37fff);
    debug_printf("Screen Capture to File: %s\n", name);
    file_write_all(name, file, 0xe0012);
    mem_free_tracked(file);
    mem_free_tracked(capture);
    scratchpad_restore_from_ram();
    rw_sky2_texcache_flush();
    screenshot_counter++;
}
