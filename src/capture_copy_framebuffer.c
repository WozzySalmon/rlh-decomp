/* capture_copy_framebuffer 0x18aa30: makes room for an 18-quad GS display list, returns when the DMA buffer has
 * none, then writes it: the tag, DTHE, ALPHA_2, FRAME_2 (the raster's texture words as its frame base, width,
 * format fields), ZBUF_2, XYOFFSET_2, SCISSOR_2 and CLAMP_2 from the raster's size, TEST_2, TEX1_2, TEX0_2 (the
 * selected state word's TBP0/TBW/PSM fields with the frame's width and height as TW and TH), PRIM, UV, RGBAQ,
 * the first sprite corner (the selected offsets), the frame's rectangle in 12.4 fixed point, the raster's
 * rectangle as the second corner, and DTHE again. The two mode sets of the draw state's offsets and 64-bit word are
 * picked by bit 0 of draw_colour_flag, the flag that picks the draw pass's other colour words too (verified from
 * the words; the GS register names and that the corners land in the raster are inferred from the packet).
 * The corners: the frame's size is the U/V end and the raster's the second X/Y, so the sprite is the frame drawn
 * to the raster's own size. Both rasters are 12 words wide (their +0xc and +0x10 are read with fields). */
#include "movie.h"
#include "renderware.h"
#include "shadow.h"

typedef unsigned long long u64;

/* One quad store to the DMA cursor: the 128-bit half of the game's own macro (see gs_push_alpha_1). */
typedef unsigned int u128 __attribute__((mode(TI)));   /* the 128-bit mode GCC 2.9 has for the R5900 */
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)

/* One quad of the packet, as four words, four floats or two 64-bit halves. */
typedef union CopyQuad {
    unsigned int w[4];
    float f[4];
    unsigned long long d[2];     /* d[0] the low half, d[1] the high */
} CopyQuad;

void capture_copy_framebuffer(void *raster_in, void *frame_in)
{
    RwRaster *raster = (RwRaster *)raster_in;
    RwRaster *frame = (RwRaster *)frame_in;
    DrawGsState *state = &draw_gs_state;
    CopyQuad quad;
    unsigned int tex_word_0, tex_word_1;
    unsigned long long tex_state;
    int offset_x, offset_y;
    int bits_x, bits_y;
    int i;

    if (draw_colour_flag & 1) {
        offset_y = state->offset_y_b;
        offset_x = state->offset_x_b;
    } else {
        offset_y = state->offset_y_a;
        offset_x = state->offset_x_a;
    }
    if (rwsky_dma_ensure_packet_space(1, -18) == 0)
        return;

    quad.d[0] = 0x1000000000008011ULL;              /* the GIF tag: one A+D write, end of packet */
    quad.d[1] = 14;
    PUSH_QUAD(&quad);
    quad.d[0] = 0;
    quad.d[1] = 69;                                 /* DTHE */
    PUSH_QUAD(&quad);
    quad.d[0] = 0x8000000064ULL;
    quad.d[1] = 67;                                 /* ALPHA_2 */
    PUSH_QUAD(&quad);
    rw_sky2_raster_get_tex_words(raster, &tex_word_0, &tex_word_1);
    tex_state = ((u64)tex_word_0 << 32) | tex_word_1;
    quad.d[0] = ((tex_state & 0x3fff) >> 5) | (((tex_state >> 14) & 0x3f) << 16)
              | (((tex_state >> 20) & 0x3f) << 24);
    quad.d[1] = 77;                                 /* FRAME_2 */
    PUSH_QUAD(&quad);
    quad.d[0] = 0;
    quad.d[1] = 79;                                 /* ZBUF_2 */
    PUSH_QUAD(&quad);
    quad.d[0] = (u64)offset_x | ((u64)offset_y << 32);
    quad.d[1] = 25;                                 /* XYOFFSET_2 */
    PUSH_QUAD(&quad);
    quad.d[0] = (u64)(raster->width - 1) << 16 | (u64)(raster->height - 1) << 48;
    quad.d[1] = 65;                                 /* SCISSOR_2 */
    PUSH_QUAD(&quad);
    quad.d[0] = 5;
    quad.d[1] = 9;                                  /* CLAMP_2 */
    PUSH_QUAD(&quad);
    quad.d[0] = 0x20000;
    quad.d[1] = 72;                                 /* TEST_2: the depth test */
    PUSH_QUAD(&quad);
    quad.d[0] = 0x100000061ULL;
    quad.d[1] = 21;                                 /* TEX1_2 */
    PUSH_QUAD(&quad);

    /* b first, then a, not if/else: GCC 2.9's reorg fills the delay slot of a branch-likely with the else arm's
     * load and annuls it, so the if/else leaves tex_state stale when the flag's bit 0 is clear (its words:
     * beqzl v0,then; ld b; ld a). Found by swap_check on playthrough-20261106-093447/u0000302-74 (one scratchpad
     * word, TEX0's TBW); both loads run here and the flag picks a. */
    tex_state = state->tex_state_b;
    if (draw_colour_flag & 1)
        tex_state = state->tex_state_a;
    bits_x = 0;
    bits_y = 0;
    for (i = 1; i < frame->width; i <<= 1)
        bits_x++;
    for (i = 1; i < frame->height; i <<= 1)
        bits_y++;
    quad.d[0] = ((tex_state & 0x1ff) << 5) | ((u64)bits_y << 30) | (((tex_state >> 24) & 0x3f) << 20)
              | (((tex_state >> 16) & 0x3f) << 14) | ((u64)bits_x << 26);
    quad.d[1] = 7;                                  /* TEX0_2 */
    PUSH_QUAD(&quad);
    quad.d[0] = 854;
    quad.d[1] = 0;                                  /* PRIM */
    PUSH_QUAD(&quad);
    quad.d[0] = 0;
    quad.d[1] = 3;                                  /* UV: the rectangle's top left */
    PUSH_QUAD(&quad);
    quad.d[0] = 0x3f80000080808080ULL;              /* RGBAQ: mid grey, Q 1.0 */
    quad.d[1] = 1;
    PUSH_QUAD(&quad);
    quad.d[0] = (u64)offset_x | ((u64)(offset_y - 16) << 16) | (0x9c40ULL << 30);   /* XYZ2: z 10000 */
    quad.d[1] = 5;
    PUSH_QUAD(&quad);
    quad.d[0] = (u64)(frame->width << 4) | ((u64)(frame->height << 4) << 16);
    quad.d[1] = 3;                                  /* UV: the frame's size, 12.4 */
    PUSH_QUAD(&quad);
    quad.d[0] = (u64)((raster->width << 4) + offset_x)
              | ((u64)((raster->height << 4) + offset_y - 16) << 16)
              | (0x9c40ULL << 30);                  /* XYZ2: the raster's second corner */
    quad.d[1] = 5;
    PUSH_QUAD(&quad);
    quad.d[0] = 0;
    quad.d[1] = 69;                                 /* DTHE again */
    PUSH_QUAD(&quad);
}
