/* capture_copy_framebuffer 0x18aa30: makes room for an 18-quad GS display list, returns when the DMA buffer has
 * none, then writes it: the tag, DTHE, ALPHA_2, FRAME_2 (from the raster's texture words), ZBUF_2, XYOFFSET_2,
 * SCISSOR_2 and CLAMP_2 from the raster's size, TEST_2, TEX1_2, TEX0_2 (the picked buffer's FRAME fields, with the
 * frame's width and height as TW and TH), PRIM, UV, RGBAQ, the first sprite corner (the picked offsets), the frame's
 * rectangle in 12.4 fixed point, the raster's rectangle as the second corner, and DTHE again. Bit 0 of
 * draw_colour_flag picks which of the display's two buffers is read (verified from the words; the GS register names
 * and that the corners land in the raster are inferred from the packet).
 * The corners: the frame's size is the U/V end and the raster's the second X/Y, so the sprite is the frame drawn
 * to the raster's own size. Both rasters are 12 words wide (their +0xc and +0x10 are read with fields).
 * Closer than src/, not replay-checked: 25 words off (2026-12-24). Left: one `or`'s operand order in the texture words'
 * quad (with the FBP term first it is right, but then the registers of the whole block are off), and the block before
 * the second size loop, where the original loads the frame's height before the packet cursor. */
#include "movie.h"
#include "renderware.h"
#include "shadow.h"
#include "packet.h"

/* GS registers field by field, as Sony's eestruct.h names them (inferred: only 64-bit bit-fields give the original's
 * odd conversions). */
typedef struct GsFrame { u64 FBP : 9, pad09 : 7, FBW : 6, pad22 : 2, PSM : 6, pad30 : 2, FBMSK : 32; } GsFrame;
typedef struct GsXyoffset { u64 OFX : 16, pad16 : 16, OFY : 16, pad48 : 16; } GsXyoffset;

/* The draw state block (renderware.h's DrawGsState, 0x3e17d0) as Sony's double-buffer record: FRAME and XYOFFSET of
 * its two buffers (offsets verified). A second name for it, since the original reaches the offsets through a pointer
 * and the frame words directly. */
typedef struct GsDrawEnv {
    char unknown_00[0x80];
    GsXyoffset xyoffset_a;       /* +0x80 */
    char unknown_88[0x168];
    GsXyoffset xyoffset_b;       /* +0x1f0 */
} GsDrawEnv;
extern GsDrawEnv draw_env AT(0x3e17d0);

void capture_copy_framebuffer(void *raster_in, void *frame_in)
{
    RwRaster *raster = (RwRaster *)raster_in;
    RwRaster *frame = (RwRaster *)frame_in;
    PacketQuad quad;
    unsigned int tex_a, tex_b;
    int offset_y, offset_x;
    int bits_y, bits_x;
    GsFrame target;
    int i;

    {
        GsDrawEnv *env = &draw_env;

        if (draw_colour_flag & 1) {
            offset_x = env->xyoffset_b.OFX;
            offset_y = env->xyoffset_b.OFY;
        } else {
            offset_x = env->xyoffset_a.OFX;
            offset_y = env->xyoffset_a.OFY;
        }
    }
    if (rwsky_dma_ensure_packet_space(1, -18)) {
        {
            quad.d[0] = 0x1000000000008011ULL;
            quad.d[1] = 14;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 0;
            quad.d[1] = 69;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 0x8000000064ULL;
            quad.d[1] = 67;
            PACKET_COPY(&quad);
        }
        rw_sky2_raster_get_tex_words(raster, &tex_a, &tex_b);
        {
            u64 tex = ((u64)tex_a << 32) | tex_b;

            quad.d[0] = (((tex >> 14) & 0x3f) << 16) | ((tex & 0x3fff) >> 5) | (((tex >> 20) & 0x3f) << 24);
            quad.d[1] = 77;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 0;
            quad.d[1] = 79;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = (u64)offset_x | ((u64)offset_y << 32);
            quad.d[1] = 25;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = ((u64)(raster->width - 1) << 16) | ((u64)(raster->height - 1) << 48);
            quad.d[1] = 65;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 5;
            quad.d[1] = 9;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 0x20000;
            quad.d[1] = 72;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 0x100000061ULL;
            quad.d[1] = 21;
            PACKET_COPY(&quad);
        }
        bits_x = 0;
        bits_y = 0;
        if (draw_colour_flag & 1)
            target = *(GsFrame *)&draw_gs_state.tex_state_a;
        else
            target = *(GsFrame *)&draw_gs_state.tex_state_b;
        i = 1;
        while (i < frame->width) {
            i <<= 1;
            bits_x++;
        }
        i = 1;
        while (i < frame->height) {
            i <<= 1;
            bits_y++;
        }
        {
            GsFrame *from = &target;

            quad.d[0] = ((u64)(from->FBP * 32) | ((u64)(from->FBW) << 14) | ((u64)(from->PSM) << 20) | ((u64)(bits_x) << 26) | ((u64)(bits_y) << 30));
            quad.d[1] = 7;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 854;
            quad.d[1] = 0;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 0;
            quad.d[1] = 3;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 0x3f80000080808080ULL;
            quad.d[1] = 1;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = (u64)offset_x | ((u64)(offset_y - 16) << 16) | (0x9c40ULL << 30);
            quad.d[1] = 5;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = (u64)(frame->width << 4) | ((u64)(frame->height << 4) << 16);
            quad.d[1] = 3;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = (u64)(offset_x + (raster->width << 4)) | ((u64)(offset_y + (raster->height << 4) - 16) << 16) | (0x9c40ULL << 30);
            quad.d[1] = 5;
            PACKET_COPY(&quad);
        }
        {
            quad.d[0] = 0;
            quad.d[1] = 69;
            PACKET_COPY(&quad);
        }
    }
}
