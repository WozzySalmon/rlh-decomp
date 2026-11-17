/* movie_frame_upload_and_draw 0x1572f8: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 292 words, original 292; only the order of four words in the inner loop's preheader separates it: the original schedules x+1, then the dead store's shift, then x*16, then the store (addiu s3 / dsll32 v0,v0 / sll s4 / sd), while ours puts the store's shift and store first and x*16, x+1 after them, because loop.c's hoisted movables carry an anti-dependence on the volatile store; and the dead movie_mode test is bnel in the original where ours is beq).
 * builds the GIF packet that uploads a decoded movie frame to the GS and draws
 * it as one sprite (verified: disassembly; roles inferred). `packet` is the packet buffer (used through its uncached
 * alias); `image` is the frame (RGBA32, width x height), `whole_frame` the third argument (0: the frame is uploaded
 * here, in 16 x 16 pixel blocks, 1024 bytes each, one small GIF packet per block: BITBLTBUF, TRXREG once, then per
 * block TRXPOS, TRXDIR and an IMAGE tag referencing the block's memory; nonzero: not uploaded here). Then one more
 * packet draws the frame as a sprite: TEXFLUSH, TEX1_1, TEX0_1, PRIM, and the UV / XYZ2 pairs of the two corners
 * ((8, 8) to (width * 16 + 8, height * 16 + 8) on the texture; (0x6c00, 0x7900) and 0x2800 x 0xe00 on the screen,
 * 640 x 224 pixels in 1/16 units); with subtitles on (screen05_toggle) that packet is opened as a CNT, otherwise
 * as an END. */
#include "movie.h"
#include "card.h"
#include "sce_dma_pack.h"

unsigned int movie_frame_upload_and_draw(unsigned int packet, unsigned char *image, int whole_frame, int width, int height)
{
    int rect[8];
    SceDmaPack pack;
    unsigned long tag_a[2] = {0x1000000000000000UL, 0xe};   /* a GIF tag, NREG 1, A+D: read-only data at 0x3f70d8 */
    unsigned long tag_b[2] = {0x1000000000008000UL, 0xe};   /* the same with EOP: at 0x3f70c8 */
    volatile unsigned long position;
    register unsigned char *img asm("$18") = image;   /* nudge: the original keeps the frame pointer in s2; no
                                                         declaration or statement order got it there */
    register int wp asm("$19") = width;   /* nudge: the original keeps width in s3 */
    register int hp asm("$20") = height;   /* nudge: the original keeps height in s4 */
    int blocks_x = wp >> 4;
    register int blocks_y asm("$23") = hp >> 4;   /* nudge: the original keeps height >> 4 in s7 */
    int x;
    int y;
    unsigned int *words;
    int dead;
    int mode;
    register int w16 asm("$21");   /* nudge: width * 16 belongs in s5, height * 16 in s6 */

    sce_dma_pack_init(&pack, (void *)((packet & 0x0fffffff) | 0x20000000));
    sce_dma_pack_reset(&pack);
    if (whole_frame == 0) {
        sce_dma_pack_open_cnt(&pack, 0, 0, 0);
        sce_dma_pack_begin_gif_tag(&pack, *(SceQword *)tag_a);
        sce_dma_pack_add_ad(&pack, 80, 0xc1b0UL << 36);
        sce_dma_pack_add_ad(&pack, 82, 0x1000000010UL);
        sce_dma_pack_end_gif_tag(&pack);
        for (x = 0; x < blocks_x; x++) {
            y = 0;
            if (blocks_y <= 0) goto no_inner;
            dead = 0;
            asm("" : "=r"(dead) : "0"(dead));   /* nudge: keeps the store's zero in a register */
            position = (unsigned long)dead << 32;
            for (; y < blocks_y; y++) {
                sce_dma_pack_open_cnt(&pack, 0, 0, 0);
                sce_dma_pack_begin_gif_tag(&pack, *(SceQword *)tag_a);
                sce_dma_pack_add_ad(&pack, 81, ((unsigned long)(x * 16) << 32) | ((unsigned long)(y * 16) << 48));
                sce_dma_pack_add_ad(&pack, 83, 0);
                sce_dma_pack_end_gif_tag(&pack);
                words = sce_dma_pack_advance_words(&pack, 4);
                *(unsigned long *)words = 0x800000000000040UL;
                *(unsigned long *)(words + 2) = 0;
                sce_dma_pack_add_ref(&pack, (void *)((unsigned int)img & 0x0fffffff), 64, 0, 0, 0);
                img += 1024;
            }
        no_inner:
            ;
        }
    }
    mode = movie_mode;
    asm volatile("" ::: "$2");   /* nudge: the original keeps movie_mode's value in v1 */
    if (mode != 0) {
        dead = 2;
        asm volatile("" : : "r"(dead));   /* nudge: keeps the original's dead conditional assignment */
    }
    rect[0] = 8;
    rect[1] = 8;
    w16 = wp * 16;
    rect[2] = w16;
    rect[3] = hp * 16;
    rect[4] = 27648;
    rect[5] = 30976;
    rect[6] = 10240;
    rect[7] = 3584;
    asm volatile("" ::: "memory");   /* nudge: the original loads screen05_toggle after the rect stores */
    if (screen05_toggle) {
        sce_dma_pack_open_cnt(&pack, 0, 0, 0);
        sce_dma_pack_begin_gif_tag(&pack, *(SceQword *)tag_a);
        sce_dma_pack_add_ad(&pack, 63, 0);
        sce_dma_pack_add_ad(&pack, 20, 96);
        sce_dma_pack_add_ad(&pack, 6, ((0xaa80UL << 18) | 0xc6c0) << 2);
        sce_dma_pack_add_ad(&pack, 0, 278);
        sce_dma_pack_add_ad(&pack, 3, rect[0] | ((unsigned long)rect[1] << 16));
        sce_dma_pack_add_ad(&pack, 5, rect[4] | ((unsigned long)rect[5] << 16));
        sce_dma_pack_add_ad(&pack, 3, (rect[0] + rect[2]) | ((unsigned long)(rect[1] + rect[3]) << 16));
        sce_dma_pack_add_ad(&pack, 5, (rect[4] + rect[6]) | ((unsigned long)(rect[5] + rect[7]) << 16));
        sce_dma_pack_end_gif_tag(&pack);
    } else {
        sce_dma_pack_open_end(&pack, 0, 0, 0);
        sce_dma_pack_begin_gif_tag(&pack, *(SceQword *)tag_b);
        sce_dma_pack_add_ad(&pack, 63, 0);
        sce_dma_pack_add_ad(&pack, 20, 96);
        sce_dma_pack_add_ad(&pack, 6, ((0xaa80UL << 18) | 0xc6c0) << 2);
        sce_dma_pack_add_ad(&pack, 0, 278);
        sce_dma_pack_add_ad(&pack, 3, rect[0] | ((unsigned long)rect[1] << 16));
        sce_dma_pack_add_ad(&pack, 5, rect[4] | ((unsigned long)rect[5] << 16));
        sce_dma_pack_add_ad(&pack, 3, (rect[0] + rect[2]) | ((unsigned long)(rect[1] + rect[3]) << 16));
        sce_dma_pack_add_ad(&pack, 5, (rect[4] + rect[6]) | ((unsigned long)(rect[5] + rect[7]) << 16));
        sce_dma_pack_end_gif_tag(&pack);
    }
    return sce_dma_pack_close_tag(&pack);
}
