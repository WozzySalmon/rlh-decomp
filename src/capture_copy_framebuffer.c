/* capture_copy_framebuffer 0x18aa30: MATCH (match_check.py).
 * Makes room for an 18-quad GS display list, returns when the DMA buffer has none, then writes it, one GS register a
 * quad after the tag. Bit 0 of draw_colour_flag picks which of the display's two buffers is read (verified from the
 * words; the GS register names and that the corners land in the raster are inferred from the packet).
 * The corners: the frame's size is the U/V end and the raster's the second X/Y, so the sprite is the frame drawn
 * to the raster's own size. Both rasters are 12 words wide (their +0xc and +0x10 are read with fields).
 * nudge: `i = frame->height;` before the packet is a value nothing uses. The original reads the frame's height
 * somewhere before its first packet: that is what puts the height ahead of the packet cursor where both are loaded
 * between the two size loops (verified: the only thing found that does; what the read was for is open). */
#include "movie.h"
#include "renderware.h"
#include "shadow.h"
#include "packet.h"

/* GS registers field by field, as Sony's eestruct.h names them (inferred: only 64-bit bit-fields give the original's
 * odd conversions). */
typedef struct GsFrame { u64 FBP : 9, pad09 : 7, FBW : 6, pad22 : 2, PSM : 6, pad30 : 2, FBMSK : 32; } GsFrame;
typedef struct GsXyoffset { u64 OFX : 16, pad16 : 16, OFY : 16, pad48 : 16; } GsXyoffset;

/* The draw state block (DrawGsState) as Sony's double-buffer record: XYOFFSET of its two buffers (offsets verified). */
typedef struct GsDrawEnv {
    char unknown_00[0x80];       /* +0x00 the double-buffer block before the first XYOFFSET; not read here (verified) */
    GsXyoffset xyoffset_a;       /* +0x80 */
    char unknown_88[0x168];      /* +0x88 the block between the two XYOFFSETs; not read here (verified) */
    GsXyoffset xyoffset_b;       /* +0x1f0 */
} GsDrawEnv;

/* One GS register's quad: the value, then the register's number. A plain block, not a do-while: the values would be
 * worked out in another order (verified). */
#define GS_REGISTER(value, number) { \
    quad.d[0] = (value); \
    quad.d[1] = (number); \
    PACKET_COPY(&quad); \
}

/* The sprite's depth, 0x9c40, in the third field of XYZ2. */
#define SPRITE_DEPTH (0x9c40ULL << 30)

void capture_copy_framebuffer(void *raster_in, void *frame_in)
{
    RwRaster *raster = (RwRaster *)raster_in;
    RwRaster *frame = (RwRaster *)frame_in;
    GsDrawEnv *env = (GsDrawEnv *)&draw_gs_state;
    PacketQuad quad;
    unsigned int tex_a, tex_b;
    int offset_y, offset_x;
    int bits_y, bits_x;
    GsFrame target;
    GsFrame *from;
    u64 tex;
    int i;

    if (draw_colour_flag & 1) {
        offset_x = env->xyoffset_b.OFX;
        offset_y = env->xyoffset_b.OFY;
    } else {
        offset_x = env->xyoffset_a.OFX;
        offset_y = env->xyoffset_a.OFY;
    }
    i = frame->height;
    if (rwsky_dma_ensure_packet_space(1, -18)) {
        GS_REGISTER(0x1000000000008011ULL, 14);                              /* the tag */
        GS_REGISTER(0, 69);                                                  /* DTHE */
        GS_REGISTER(0x8000000064ULL, 67);                                    /* ALPHA_2 */
        rw_sky2_raster_get_tex_words(raster, &tex_a, &tex_b);
        tex = ((u64)tex_a << 32) | tex_b;
        GS_REGISTER(((tex & 0x3fff) >> 5) | (((tex >> 14) & 0x3f) << 16) | (((tex >> 20) & 0x3f) << 24), 77);   /* FRAME_2 */
        GS_REGISTER(0, 79);                                                  /* ZBUF_2 */
        GS_REGISTER((u64)offset_x | ((u64)offset_y << 32), 25);              /* XYOFFSET_2 */
        GS_REGISTER(((u64)(raster->width - 1) << 16) | ((u64)(raster->height - 1) << 48), 65);   /* SCISSOR_2 */
        GS_REGISTER(5, 9);                                                   /* CLAMP_2 */
        GS_REGISTER(0x20000, 72);                                            /* TEST_2 */
        GS_REGISTER(0x100000061ULL, 21);                                     /* TEX1_2 */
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
        from = &target;
        GS_REGISTER((u64)(from->FBP * 32) | ((u64)from->FBW << 14) | ((u64)from->PSM << 20) | ((u64)bits_x << 26)
                    | ((u64)bits_y << 30), 7);                               /* TEX0_2 */
        GS_REGISTER(854, 0);                                                 /* PRIM */
        GS_REGISTER(0, 3);                                                   /* UV */
        GS_REGISTER(0x3f80000080808080ULL, 1);                               /* RGBAQ */
        GS_REGISTER((u64)offset_x | ((u64)(offset_y - 16) << 16) | SPRITE_DEPTH, 5);   /* XYZ2: the first corner */
        GS_REGISTER((u64)(frame->width << 4) | ((u64)(frame->height << 4) << 16), 3);
        GS_REGISTER((u64)(offset_x + (raster->width << 4)) | ((u64)(offset_y + (raster->height << 4) - 16) << 16)
                    | SPRITE_DEPTH, 5);                                      /* and the second */
        GS_REGISTER(0, 69);
    }
}
