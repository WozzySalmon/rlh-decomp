/* fx_static_node_render 0x181e10: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is
 * written with RenderWare's packet macros and Sony's GIF tag macros, its colour words are fields of the draw state
 * block, and the register quads that carry floats keep their stores in order).
 * Draws one mesh of a biogrowth (the callback for a whole mesh, slot 5 of the static
 * effects' node): it makes the material's texture resident, sets the blend state when the raster changed, writes the
 * DMA packet, then counts a use of the mesh's buffer and returns 1. The packet, in order (verified from the words;
 * what the words mean is inferred from the GS packet format and the port's biogrowth.md):
 *  - the opening tag, then GS registers for the first pass: the frame and depth buffers, the base texture with its
 *    alpha, the blend, clamp, offset and scissor words;
 *  - the VU program's header quad and its tag (a strip or a list), then the registers for the passes after it: the
 *    base texture, the mask texture and the highlight texture, each with its own frame mask and blend;
 *  - the gloss and highlight lookups' biases and offsets, the atomic's matrix with three weights in its spare words,
 *    the ripple's phases and its wave;
 *  - the alpha blend and draw state words, the instance's colour, scale vector and scale (as bolt_node_render's);
 *  - the clipper's mode and its two draw tables;
 *  - the blend registers: set when the instance has a material (+0x40), put back when they were set, else padding;
 *  - the texture, when it isn't the one already set, and a reference to the mesh's own packet.
 * Counted as forced for its volatile scratch quad, but that is probably the original's own (inferred: the original
 * leaves an empty slot after a jump, which GCC does for a store to the stack only when it is volatile). Marked so,
 * 2026-12-24. */
#include "fx_static.h"
#include "renderware.h"
#include "model_instance.h"
#include "system.h"
#include "bolt.h"
#include "shadow.h"
#include "packet.h"

typedef struct GrowthTexture {
    void *raster;                /* +0x00 */
} GrowthTexture;

/* The growth record (fx_static_instances, 0x313318) as this draw reads it: a copy of the actor's words plus the
 * state fx_static_register_instance and fx_static_node_instance keep (offsets verified; the word numbers are the
 * port's biogrowth.md, and which word means what there is inferred). */
typedef struct GrowthRecord {
    float amplitude;             /* +0x00 word 18: the ripple's amplitude */
    float wave_x;                /* +0x04 word 12 */
    float wave_y;                /* +0x08 word 13 */
    float wave_z;                /* +0x0c word 14 */
    RwV3d phase_start;           /* +0x10 words 9-11: the phases fx_static_register_instance copies to +0x5c */
    RwV3d phase_step;            /* +0x1c words 15-17: what fx_static_node_instance adds each draw */
    GrowthTexture *base_texture; /* +0x28 word 19 */
    float gloss_weight;          /* +0x2c word 20: the gloss colour's scale, and the matrix at row's w */
    float gloss_offset_x;        /* +0x30 word 23: the gloss offset before any turn (fx_static_register_instance copies it to +0x68) */
    float gloss_angle;           /* +0x34 word 24: the gloss offset's turn per draw */
    float gloss_bias_x;          /* +0x38 word 21: the gloss lookup's bias */
    float gloss_bias_y;          /* +0x3c word 22 */
    GrowthTexture *mask_texture;    /* +0x40 word 25 */
    GrowthTexture *spec_texture;    /* +0x44 word 26 */
    float spec_weight;           /* +0x48 word 27: the highlight colour's scale, and the matrix right row's w */
    float spec_offset_x;         /* +0x4c word 30: the highlight offset before any turn (copied to +0x70) */
    float spec_angle;            /* +0x50 word 31: the highlight offset's turn per draw */
    float spec_bias_x;           /* +0x54 word 28: the highlight lookup's bias */
    float spec_bias_y;           /* +0x58 word 29 */
    RwV3d phase;                 /* +0x5c the phases the draw uploads (advanced by fx_static_node_instance) */
    float gloss_offset_x_now;    /* +0x68 the gloss lookup's offset x (fx_static_register_instance copies +0x30 here) */
    float gloss_offset_y_now;    /* +0x6c */
    float spec_offset_x_now;     /* +0x70 the highlight lookup's offset x (copied from +0x4c) */
    float spec_offset_y_now;     /* +0x74 */
    void *key;                   /* +0x78 the atomic the record belongs to */
} GrowthRecord;

/* The record the instance's pointer at +0x40 points at as this draw reads it (offsets verified; roles open): its
 * first word is a raster (the texture cache and the format byte), its +0x30 byte says whether the base texture
 * names a mask, and three words select the blend and test state. */
typedef struct GrowthMaterial {
    void *raster;                /* +0x00 the material's raster (verified: rw_sky2_texcache_select_raster's argument) */
    void *dictionary, *dictionary_link_next, *dictionary_link_prev;   /* +0x04 as RwTexture (inferred) */
    char name[32];               /* +0x10 RwTexture.name */
    char masked;                 /* +0x30 nonzero when the base texture has a mask name: the mask and highlight passes then write no pixels (inferred from the port's biogrowth.md) */
    char mask_rest[31];          /* +0x31 the rest of RwTexture.mask */
    int ref_count;               /* +0x50 RwTexture.ref_count */
    int filter_mode;             /* +0x54 RwTexture.filter_mode, 2 to 6: sets TEX1's MMAG and MMIN bits (verified) */
    int u_address_mode;          /* +0x58 RwTexture.u_address_mode; 3 (clamp) sets CLAMP's WMS (verified) */
    int v_address_mode;          /* +0x5c RwTexture.v_address_mode; 3 (clamp) sets CLAMP's WMT (verified) */
} GrowthMaterial;

#define GROWTH_MATERIAL(instance) (*(GrowthMaterial **)((char *)(instance) + 0x40))

/* The weight the matrix's up row carries (this draw alone reads it). */
OWN(0x410088, float fx_static_view_share);

/* Each DEBUG_STUB() stands where a macro of RenderWare's ends (inferred: the original's instructions are never
 * moved across those places). */
int fx_static_node_render(struct ModelInstance *instance)
{
    PacketQuad quad;
    RpMaterial *material;
    RwRasterInfo *raster;
    RwMatrix matrix;
    PacketQuad unused;           /* the original leaves 16 bytes here that nothing touches (verified: its frame) */
    RpAtomic *atomic;
    GrowthRecord *rec;
    RwMatrix *atomic_ltm;
    RwMatrix *camera_ltm;
    unsigned int tex0_a, tex0_b, tex1_a, tex1_b, tex2_a, tex2_b, tex3_a, tex3_b;
    int mode;
    u128 word;
    u128 packed;
    u64 hi;
    u64 count, value;
    u64 address;
    u64 tex1;
    char *shared;
    PacketBuffer *owner;
    int *buffer;
    unsigned int flags;
    int texture, old_texture;

    if (*(RpMaterial **)((char *)instance + 0x40) != 0)
        rw_sky2_texcache_ensure_resident((*(RpMaterial **)((char *)instance + 0x40))->texture);
    do {
        material = *(RpMaterial **)((char *)instance + 0x40);
        raster = 0;
        if (material != 0)
            raster = (RwRasterInfo *)material->texture;
    } while (0);
    if ((void *)raster != draw_last_raster) {
        u64 bits;

        draw_last_raster = raster;
        draw_state_a = 0;
        if (raster != 0) {
            int format = raster->format_high & 0xf;

            draw_state_a = (format == 1) | (format == 5);
            bits = draw_state_bits | 0x10;
            draw_state_bits = bits;
            rw_sky2_texcache_select_raster(raster, 0);
        } else {
            bits = draw_state_bits & ~0x10ULL;
            draw_state_bits = bits;
        }
        if (draw_state_a)
            draw_regs_a |= 1;
        else
            draw_regs_a &= ~1ULL;
        if (material != 0) {
            tex1 = draw_regs_c & ~0x1e0ULL;
            GS_TEX1_FILTER(tex1, *(int *)((char *)material + 0x54));
            draw_regs_c = tex1;
            draw_regs_b = 0;
            {
                int wrap;

                DEBUG_STUB();
                wrap = 3;
                if (*(int *)((char *)material + 0x58) == wrap)
                    draw_regs_b = 1;
                if (*(int *)((char *)material + 0x5c) == wrap)
                    draw_regs_b |= 4;
            }
        }
    }
    rwsky_dma_open_packet(0x88000501, -49);
    do {
        u128 out;
        u64 low;
        u64 high;

        low = 0x1000002e;
        high = 0;
        MAKE128(out, high, low);
        PACKET_ADD(out);
    } while (0);
    memset(&matrix, 0, 64);
    atomic = instance->atomic;
    rec = (GrowthRecord *)fx_static_find_instance(atomic);
    {
        VOLATILE_QUAD(quad)->w[0] = 0;
        VOLATILE_QUAD(quad)->w[1] = 0;
        VOLATILE_QUAD(quad)->w[2] = 0;
        VOLATILE_QUAD(quad)->w[3] = 0x5000000b;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0x100000000000800aULL;
        quad.d[1] = 14;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = draw_frame_word;
        quad.d[1] = 77;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = draw_zbuf_word;
        quad.d[1] = 79;
        PACKET_COPY(&quad);
    }
    rw_sky2_raster_get_tex_words(rec->base_texture->raster, &tex0_a, &tex0_b);
    tex0_a |= 4;
    {
        quad.d[1] = 7;
        quad.d[0] = ((u64)tex0_a << 32) | tex0_b;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0x100000061ULL;
        quad.d[1] = 21;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = draw_regs_b;
        quad.d[1] = 9;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0x50000;
        quad.d[1] = 72;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0x8000000058ULL;
        quad.d[1] = 67;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = draw_offset_word;
        quad.d[1] = 25;
        PACKET_COPY(&quad);
    }
    {
        if (draw_colour_flag & 1)
            quad.d[0] = draw_gs_state.scissor_b;
        else
            quad.d[0] = draw_gs_state.scissor_a;
        quad.d[1] = 65;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0;
        quad.d[1] = 75;
        PACKET_COPY(&quad);
    }
    {
        VOLATILE_QUAD(quad)->w[0] = 0;
        VOLATILE_QUAD(quad)->w[1] = 0;
        VOLATILE_QUAD(quad)->w[2] = 0x01000101;
        VOLATILE_QUAD(quad)->w[3] = 0x6c1203be;
        PACKET_COPY(&quad);
    }
    {
        u64 prim = 4;

        if (instance->draw_flags & 4)
            prim = 3;
        quad.d[0] = GIF_TAG(3, 1, 1, GS_PRIM(prim, 1, 1, instance->draw_flags & 1, 1, 0, 0, 1, 0), 0, 3);
        quad.d[1] = 0x412;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0x1000000000000003ULL;
        quad.d[1] = 14;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = draw_frame_word;
        quad.w[1] = 0xff000000;
        quad.d[1] = 77;
        PACKET_COPY(&quad);
    }
    rw_sky2_raster_get_tex_words(rec->base_texture->raster, &tex1_a, &tex1_b);
    {
        address = tex1_a;
        address <<= 32;
        address |= tex1_b;
        quad.d[0] = address;
        quad.d[1] = 7;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0x8000000058ULL;
        quad.d[1] = 67;
        PACKET_COPY(&quad);
    }
    do {
        unsigned int mask;

        quad.d[0] = draw_frame_word;
        if (GROWTH_MATERIAL(instance)->masked == 0) {
            mask = 0x00ffffff;
            quad.w[1] = mask;
        } else {
            mask = 0xffffffff;
            quad.w[1] = mask;
        }
        quad.d[1] = 77;
        PACKET_COPY(&quad);
    } while (0);
    rw_sky2_raster_get_tex_words(rec->mask_texture->raster, &tex2_a, &tex2_b);
    {
        address = tex2_a;
        address <<= 32;
        address |= tex2_b;
        quad.d[0] = address;
        quad.d[1] = 7;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0x800000005aULL;
        quad.d[1] = 67;
        PACKET_COPY(&quad);
    }
    do {
        quad.d[0] = draw_frame_word;
        quad.d[1] = 77;
        if (GROWTH_MATERIAL(instance)->masked == 0)
            VOLATILE_QUAD(quad)->w[1] = 0;
        else
            VOLATILE_QUAD(quad)->w[1] = 0xffffffff;
        PACKET_COPY(&quad);
    } while (0);
    rw_sky2_raster_get_tex_words(rec->spec_texture->raster, &tex3_a, &tex3_b);
    {
        address = tex3_b;
        hi = tex3_a;
        hi <<= 32;
        hi |= address;
        quad.d[0] = hi;
        quad.d[1] = 7;
        PACKET_COPY(&quad);
    }
    {
        quad.d[0] = 0x8000000058ULL;
        quad.d[1] = 67;
        PACKET_COPY(&quad);
    }
    {
        VOLATILE_QUAD(quad)->f[0] = rec->gloss_bias_x;
        VOLATILE_QUAD(quad)->f[1] = rec->gloss_bias_y;
        VOLATILE_QUAD(quad)->f[2] = rec->gloss_offset_x_now + 0.5f;
        VOLATILE_QUAD(quad)->f[3] = rec->gloss_offset_y_now + 0.5f;
        PACKET_COPY(&quad);
    }
    {
        VOLATILE_QUAD(quad)->f[0] = rec->spec_bias_x;
        VOLATILE_QUAD(quad)->f[1] = rec->spec_bias_y;
        VOLATILE_QUAD(quad)->f[2] = rec->spec_offset_x_now + 0.5f;
        VOLATILE_QUAD(quad)->f[3] = rec->spec_offset_y_now + 0.5f;
        PACKET_COPY(&quad);
    }
    {
        RwCamera *camera = render_camera;

        atomic_ltm = RwFrameGetLTM(atomic->frame);
        camera_ltm = RwFrameGetLTM(camera->frame);
    }
    RwMatrixInvert(&matrix, camera_ltm);
    RwMatrixMultiply(&matrix, atomic_ltm, &matrix);
    *(float *)&matrix.flags = rec->spec_weight;
    *(float *)&matrix.pad1 = fx_static_view_share;
    *(float *)&matrix.pad2 = rec->gloss_weight;
    DEBUG_STUB();
    PACKET_COPY(&matrix.right);
    PACKET_COPY(&matrix.up);
    PACKET_COPY(&matrix.at);
    {
        quad.f[0] = rec->phase.x;
        quad.f[1] = rec->phase.y;
        quad.f[2] = rec->phase.z;
        quad.w[3] = 0;
        PACKET_COPY(&quad);
    }
    {
        VOLATILE_QUAD(quad)->f[0] = rec->wave_x;
        VOLATILE_QUAD(quad)->f[1] = rec->wave_y;
        VOLATILE_QUAD(quad)->f[2] = rec->wave_z;
        VOLATILE_QUAD(quad)->f[3] = rec->amplitude;
        PACKET_COPY(&quad);
    }
    PACKET_TAG(0x6c0103fa01000404ULL);
    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;
    {
        u64 bits;

        if (draw_alpha_flag | draw_state_a) {
            bits = draw_state_bits | 0x40;
            draw_state_bits = bits;
        } else {
            bits = draw_state_bits & ~0x40ULL;
            draw_state_bits = bits;
        }
    }
    do {
        unsigned int *gs_word = &draw_gs_quad[1];

    *gs_word &= 0xfc007fff;
    *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
        PACKET_COPY(gs_word - 1);
    } while (0);
    PACKET_TAG(0x6c0103fb01000404ULL);
    do {
        float x, y, z, w;
        float scale, alpha_scale;
        u128 quad;

        scale = 0.0039215689f;
        DEBUG_STUB();
        x = ((unsigned char *)instance)[0x44];
        alpha_scale = 0.0019700117f;
        y = ((unsigned char *)instance)[0x45];
        z = ((unsigned char *)instance)[0x46];
        w = ((unsigned char *)instance)[0x47];
        FLOATS_SCALED(quad, x, y, z, w, scale, alpha_scale);
        do { PACKET_ADD(quad); } while (0);
    } while (0);
    {
        u128 out;
        u64 high;

        high = 0x6c0103fc01000404ULL;
        MAKE128(out, high, (u64)(0));
        PACKET_ADD(out);
    }
    do {
        float *data = *(float **)((char *)instance + 0x3c);
        float scale = 255.00002f;
        float x, y, z, w;
        u128 quad;

        x = data[0];
        y = data[1];
        z = data[2];
        w = instance->scale;
        FLOATS_SCALED_W(quad, x, y, z, w, scale);
        do { PACKET_ADD(quad); } while (0);
    } while (0);
    mode = instance->draw_flags & 7;
    {
        u64 low;

        low = 0;
        hi = 0x6c0303fd01000404ULL;
        MAKE128(packed, hi, low);
        PACKET_ADD(packed);
    }
    DEBUG_STUB();
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PACKET_COPY(&bolt_draw_table_2);
        PACKET_COPY(&bolt_draw_table_3);
    } else {
        PACKET_COPY(&bolt_draw_table_0);
        PACKET_COPY(&bolt_draw_table_1);
    }
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 32;
    {
        hi = ((u64)draw_word_b << 32) | draw_word_a;
        MAKE128(packed, hi, (mode));
        PACKET_ADD(packed);
    }
    do {
        if (*(int *)((char *)instance + 0x40) != 0) {
            {
                count = 0x5000000400000000ULL;
                MAKE128(packed, count, (u64)(0));
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
            {
                value = 0x1000000000008003ULL;
                count = 14;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
            {
                value = draw_regs_a;
                count = 71;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
            {
                value = draw_regs_c;
                count = 20;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
            {
                value = draw_regs_b;
                count = 8;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
        } else if ((int)(draw_regs_a & 1)) {
            PACKET_ZERO();
            PACKET_ZERO();
            draw_regs_a &= ~1ULL;
            {
                count = 0x5000000200000000ULL;
                MAKE128(packed, count, (u64)(0));
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
            {
                value = 0x1000000000008001ULL;
                count = 14;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
            {
                value = draw_regs_a;
                count = 71;
                MAKE128(packed, count, value);
                PACKET_ADD(packed);
            }
            DEBUG_STUB();
        } else {
            PACKET_ZERO();
            PACKET_ZERO();
            PACKET_ZERO();
            PACKET_ZERO();
            PACKET_ZERO();
        }
    } while (0);
    do {
        flags = instance->draw_flags;
        instance->texture_index = ((flags & 0x10) >> 2) | ((flags & 8) >> 2) | ((flags & 0x20) >> 5);
    } while (0);
    shared = (char *)instance->shared_record;
    old_texture = draw_dma_ref;
    texture = (*(int **)(shared + 0x24))[instance->texture_index];
    if (old_texture != texture) {
        {
            u128 out;
            u64 low;

            low = ((u64)(unsigned int)texture << 32) | 0x50000000;
            MAKE128(out, (u64)(0), low);
            PACKET_ADD(out);
        }
        DEBUG_STUB();
        draw_dma_ref = texture;
    }
    owner = **(PacketBuffer ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    {
        u64 high;

        address = ((u64)(unsigned int)buffer[2] << 32) | 0x50000000;
        high = ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000;
        MAKE128(word, high, address);
        PACKET_ADD(word);
    }
    DEBUG_STUB();
    {
        u64 high;

        address = 0xf0000000UL;
        high = 0;
        MAKE128(word, high, address);
        PACKET_ADD(word);
    }
    DEBUG_STUB();
    rwsky_dma_open_packet(1, 0);
    {
        int uses;

        DIntr();
        uses = owner->uses + 1;
        owner->uses = uses;
        EIntr();
    }
    if (++buffer[1] == 1)
        rwsky_dma_register_buffer(buffer);
    return 1;
}
