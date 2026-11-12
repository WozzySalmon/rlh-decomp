/* fx_static_node_render 0x181e10: the growth effect's material callback slot 5 (biogrowth): it syncs the GS
 * texture state with the material's raster, writes the effect's DMA packet and counts a use of the buffer.
 * First the sync: a raster new since the last draw sets the alpha state (its pixel format's high nibble 1 or 5) and
 * the texture cache's selection, and a new alpha state sets bit 0 of draw_regs_a. Then it opens a 46-word DMA
 * packet and writes: the tag; a zero quad and the VU program's three-word header; the material's base texture's
 * two words with the cache flags; the texture, colour and test uploads; the growth record's two lookup quads (the
 * gloss and highlight biases and their scroll offsets, each offset plus 0.5); the object-to-camera matrix (the
 * atomic's frame matrix times the inverse of the camera's) with the record's two weights and 0.25 in its spare
 * slots; the record's phases, wave frequencies and amplitude; the instance's colour and vector floats; the
 * clipper-dependent mode quads with draw_word_a and draw_word_b; and one of three tails on whether the instance has
 * a material (the five draw-state words) or draw_regs_a's bit 0 (two zero quads, the state word and the two
 * registers) or neither (five zero quads). Last it references the mesh's texture data when that changed, closes the
 * packet and counts a use of the buffer.
 * The packet's four GS state words (0x6c0103fa, 3fb, 3fc, 6c0303fd) sit between the data quads, not before them:
 * 3fa before the gs quad, 3fb after it, 3fc after the colour quad, 6c0303fd after the vector quad (verified: each
 * was built by a shift chain in the disassembly, and the order was checked against the original's packet in the
 * scratchpad).
 * Offsets are from the disassembly (verified). The material's fields at +0x54, +0x58 and +0x5c are read as blend
 * and test selectors (verified use; what they are is open); the growth record's field names follow the port's
 * biogrowth.md (inferred: word numbers there).
 * Returns 1 (verified: addiu v0,zero,1 before its last test); the header's prototype needs to become
 * `int fx_static_node_render(struct ModelInstance *instance);` (the proposal in build/pass2/w13/proposal/).
 * The 128-bit packet words are built with a pcpyld macro where the original uses one (GCC has no operator that
 * joins two 64-bit halves, as gs_push_alpha_1 does) and through a quad on the stack where the original stores its
 * halves there. It does not match word for word (match_check.py: 955 words differ, ours 949 words, original 973):
 * the original packs its float quads and its colour quad with mfc1 / pexew / ppacw, which this compiler cannot
 * emit from C, so every word after the first such quad is off by four. */
#include "fx_static.h"
#include "renderware.h"
#include "model_instance.h"
#include "system.h"
#include "movie_queue.h"
#include "bolt.h"
#include "shadow.h"

typedef unsigned long long u64;

/* 128-bit words of the packet (the game's own pcpyld macro; see gs_push_alpha_1). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { u128 _w; MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)
#define PUSH_QVAL(V) do { *((u128 *)dma_cursor)++ = (V); } while (0)
#define PUSH_FLOATS(X, Y, Z, W) do { float _x = (X), _y = (Y), _z = (Z), _w = (W); float *_f = (float *)dma_cursor; _f[0] = _x; _f[1] = _y; _f[2] = _z; _f[3] = _w; dma_cursor += 2; } while (0)

/* One quad of the packet, as four words, four floats or two 64-bit halves. */
typedef union GrowthQuad {
    unsigned int w[4];
    float f[4];
    unsigned long long d[2];     /* d[0] the low half, d[1] the high */
} GrowthQuad;

/* The texture the growth record names: its raster is the first word (verified: the record's words 19, 25 and 26
 * are each loaded once and the result goes to the raster routines). */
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
    char unknown_04[0x2c];
    char masked;                 /* +0x30 nonzero when the base texture has a mask name: the mask and highlight passes then write no pixels (inferred from the port's biogrowth.md) */
    char unknown_31[0x23];
    int blend;                   /* +0x54 2 to 6: picks the ALPHA bits cached in draw_regs_c (verified use; role inferred) */
    int alpha_mode;              /* +0x58 3 sets bit 0 of draw_regs_b (verified use; role open) */
    int test_mode;               /* +0x5c 3 sets bit 2 of draw_regs_b (verified use; role open) */
} GrowthMaterial;

/* The record the instance's pointer at +0x30 points at (offsets verified, roles open). */
typedef struct GrowthBufferOwner {
    char unknown_00[0x18];
    int uses;                    /* +0x18 counted up with interrupts off */
    int count;                   /* +0x1c */
    unsigned int address;        /* +0x20 */
} GrowthBufferOwner;

/* The weight the matrix's up row carries (the .sdata float at 0x410088, which this draw alone reads). */
OWN(0x410088, float fx_static_view_share);

int fx_static_node_render(struct ModelInstance *instance)
{
    GrowthMaterial *material;
    GrowthRecord *rec;
    void *raster;
    RwMatrix matrix;
    RwMatrix *atomic_ltm;
    RwMatrix *camera_ltm;
    float *data;
    GrowthQuad quad;
    u128 zero = 0;
    unsigned int word_0, word_1;
    unsigned int mode, flags;
    unsigned int *gs_word;
    BoltQuad *src;
    char *shared;
    int ref;
    GrowthBufferOwner *owner;
    int *buffer;
    unsigned long long regs;

    material = *(GrowthMaterial **)((char *)instance + 0x40);
    raster = 0;
    if (material != 0) {
        rw_sky2_texcache_ensure_resident(material->raster);
        material = *(GrowthMaterial **)((char *)instance + 0x40);
        if (material != 0)
            raster = material->raster;
    }
    if (raster != draw_last_raster) {
        draw_last_raster = raster;
        draw_state_a = 0;
        if (raster != 0) {
            unsigned int format = ((unsigned char *)raster)[0x23] & 0xf;

            draw_state_a = (format == 1) || (format == 5);
            draw_state_bits |= 0x10;
            rw_sky2_texcache_select_raster(raster, 0);
        } else {
            draw_state_bits &= ~0x10ULL;
        }
        if (draw_state_a)
            draw_regs_a |= 1;
        else
            draw_regs_a &= ~1ULL;
        if (material == 0)
            goto open_packet;
        regs = draw_regs_c & ~0x1e0ULL;
        switch (material->blend) {
        case 6:
            regs |= 0x160;
            break;
        case 5:
            regs |= 0xc0;
            break;
        case 4:
            regs |= 0x120;
            break;
        case 3:
            regs |= 0x80;
            break;
        case 2:
            regs |= 0x60;
            break;
        }
        draw_regs_c = regs;
        draw_regs_b = 0;
        if (material->alpha_mode == 3)
            draw_regs_b = 1;
        if (material->test_mode == 3)
            draw_regs_b |= 4;
    }

open_packet:
    rwsky_dma_open_packet(0x88000501, -49);
    PUSH_PAIR(0x1000002e, 0);                     /* the A+D tag: 46 packet words follow */
    memset(&matrix, 0, 64);
    rec = (GrowthRecord *)fx_static_find_instance(instance->atomic);
    quad.w[0] = 0;
    quad.w[1] = 0;
    quad.w[2] = 0;
    quad.w[3] = 0x5000000b;
    PUSH_QUAD(&quad);
    quad.d[0] = 0x100000000000800aULL;
    quad.d[1] = 14;
    PUSH_QUAD(&quad);
    quad.d[0] = draw_frame_word;
    quad.d[1] = 77;
    PUSH_QUAD(&quad);
    quad.d[0] = draw_zbuf_word;
    quad.d[1] = 79;
    PUSH_QUAD(&quad);
    rw_sky2_raster_get_tex_words(rec->base_texture->raster, &word_0, &word_1);
    word_0 |= 4;
    quad.d[0] = ((u64)word_0 << 32) | word_1;
    quad.d[1] = 7;
    PUSH_QUAD(&quad);
    quad.d[0] = 0x100000061ULL;
    quad.d[1] = 21;
    PUSH_QUAD(&quad);
    quad.d[0] = draw_regs_b;
    quad.d[1] = 9;
    PUSH_QUAD(&quad);
    quad.d[0] = 0x50000;
    quad.d[1] = 72;
    PUSH_QUAD(&quad);
    quad.d[0] = 0x8000000058ULL;
    quad.d[1] = 67;
    PUSH_QUAD(&quad);
    quad.d[0] = draw_offset_word;
    quad.d[1] = 25;
    PUSH_QUAD(&quad);
    quad.d[0] = (draw_colour_flag & 1) ? draw_colour_word_b : draw_colour_word_a;
    quad.d[1] = 65;
    PUSH_QUAD(&quad);
    quad.d[0] = 0;
    quad.d[1] = 75;
    PUSH_QUAD(&quad);
    quad.w[0] = 0;                                /* the VU program's header quad */
    quad.w[1] = 0;
    quad.w[2] = 0x01000101;
    quad.w[3] = 0x6c1203be;
    PUSH_QUAD(&quad);
    flags = instance->draw_flags;
    mode = (flags & 4) ? 3 : 4;
    quad.d[0] = (((u64)(mode | 0x200 | 0x40 | 0x18 | ((flags & 1) << 5))) << 47) | 0x3000400000008003ULL;
    quad.d[1] = 0x412;
    PUSH_QUAD(&quad);
    quad.d[0] = 0x1000000000000003ULL;
    quad.d[1] = 14;
    PUSH_QUAD(&quad);
    quad.d[0] = ((u64)(unsigned int)draw_frame_word) | 0xff00000000000000ULL;
    quad.d[1] = 77;
    PUSH_QUAD(&quad);
    rw_sky2_raster_get_tex_words(rec->base_texture->raster, &word_0, &word_1);
    quad.d[0] = ((u64)word_0 << 32) | word_1;
    quad.d[1] = 7;
    PUSH_QUAD(&quad);
    quad.d[0] = 0x8000000058ULL;
    quad.d[1] = 67;
    PUSH_QUAD(&quad);
    quad.d[0] = ((u64)(unsigned int)draw_frame_word) | ((material->masked ? 0xffffffffULL : 0xffffffULL) << 32);
    quad.d[1] = 77;
    PUSH_QUAD(&quad);
    rw_sky2_raster_get_tex_words(rec->mask_texture->raster, &word_0, &word_1);
    quad.d[0] = ((u64)word_0 << 32) | word_1;
    quad.d[1] = 7;
    PUSH_QUAD(&quad);
    quad.d[0] = 0x800000005aULL;
    quad.d[1] = 67;
    PUSH_QUAD(&quad);
    quad.d[0] = ((u64)(unsigned int)draw_frame_word) | (material->masked ? 0xffffffffULL << 32 : 0);
    quad.d[1] = 77;
    PUSH_QUAD(&quad);
    rw_sky2_raster_get_tex_words(rec->spec_texture->raster, &word_0, &word_1);
    quad.d[0] = ((u64)word_0 << 32) | word_1;
    quad.d[1] = 7;
    PUSH_QUAD(&quad);
    quad.d[0] = 0x8000000058ULL;
    quad.d[1] = 67;
    PUSH_QUAD(&quad);
    quad.f[0] = rec->gloss_bias_x;
    quad.f[1] = rec->gloss_bias_y;
    quad.f[2] = rec->gloss_offset_x_now + 0.5f;
    quad.f[3] = rec->gloss_offset_y_now + 0.5f;
    PUSH_QUAD(&quad);
    quad.f[0] = rec->spec_bias_x;
    quad.f[1] = rec->spec_bias_y;
    quad.f[2] = rec->spec_offset_x_now + 0.5f;
    quad.f[3] = rec->spec_offset_y_now + 0.5f;
    PUSH_QUAD(&quad);
    atomic_ltm = RwFrameGetLTM(instance->atomic->frame);
    camera_ltm = RwFrameGetLTM(((RwCamera *)render_camera)->frame);
    RwMatrixInvert(&matrix, camera_ltm);
    RwMatrixMultiply(&matrix, atomic_ltm, &matrix);
    *(float *)&matrix.flags = rec->spec_weight;
    *(float *)&matrix.pad1 = 0.25f;
    *(float *)&matrix.pad2 = rec->gloss_weight;
    PUSH_QUAD(&matrix.right);
    PUSH_QUAD(&matrix.up);
    PUSH_QUAD(&matrix.at);
    quad.f[0] = rec->phase.x;
    quad.f[1] = rec->phase.y;
    quad.f[2] = rec->phase.z;
    quad.w[3] = 0;
    PUSH_QUAD(&quad);
    quad.f[0] = rec->wave_x;
    quad.f[1] = rec->wave_y;
    quad.f[2] = rec->wave_z;
    quad.f[3] = rec->amplitude;
    PUSH_QUAD(&quad);
    PUSH_HI(0x6c0103fa01000404ULL);
    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;
    if (draw_alpha_flag | draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40;
    gs_word = &draw_gs_quad[1];
    *gs_word &= 0xfc007fff;
    *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
    PUSH_QUAD(gs_word - 1);
    PUSH_HI(0x6c0103fb01000404ULL);
    PUSH_FLOATS(((unsigned char *)instance)[0x44] * 0.0039215689f, ((unsigned char *)instance)[0x45] * 0.0039215689f,
                ((unsigned char *)instance)[0x46] * 0.0039215689f, ((unsigned char *)instance)[0x47] * 0.0019700117f);
    PUSH_HI(0x6c0103fc01000404ULL);
    data = *(float **)((char *)instance + 0x3c);
    PUSH_FLOATS(data[0] * 255.00002f, data[1] * 255.00002f, data[2] * 255.00002f, instance->scale);
    PUSH_HI(0x6c0303fd01000404ULL);
    mode = instance->draw_flags & 7;
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PUSH_QUAD(&bolt_draw_tables[2]);
        src = &bolt_draw_tables[3];
    } else {
        PUSH_QUAD(&bolt_draw_tables[0]);
        src = &bolt_draw_tables[1];
    }
    PUSH_QUAD(src);
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 32;
    PUSH_PAIR(mode, ((u64)draw_word_b << 32) | draw_word_a);
    if (material != 0) {
        PUSH_HI(0x5000000400000000ULL);
        PUSH_PAIR(0x1000000000008003ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
        PUSH_PAIR(draw_regs_c, 20);
        PUSH_PAIR(draw_regs_b, 8);
    } else if ((int)(draw_regs_a & 1)) {
        PUSH_QVAL(zero);
        PUSH_QVAL(zero);
        draw_regs_a &= ~1ULL;
        PUSH_HI(0x5000000200000000ULL);
        PUSH_PAIR(0x1000000000008001ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
    } else {
        PUSH_QVAL(zero);
        PUSH_QVAL(zero);
        PUSH_QVAL(zero);
        PUSH_QVAL(zero);
        PUSH_QVAL(zero);
    }
    flags = instance->draw_flags;
    ((unsigned char *)instance)[0x2b] = (flags & 8) >> 2 | (flags & 0x10) >> 2 | (flags & 0x20) >> 5;
    shared = *(char **)((char *)instance + 4);
    ref = *(int *)(*(char **)(shared + 0x24) + ((unsigned char)(((unsigned char *)instance)[0x2b]) << 2));
    if (draw_dma_ref != ref) {
        PUSH_PAIR(((u64)(unsigned int)ref << 32) | 0x50000000, 0);
        draw_dma_ref = ref;
    }
    owner = **(GrowthBufferOwner ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    PUSH_PAIR(((u64)owner->address << 32) | 0x50000000,
              ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000);
    PUSH_PAIR(0xf0000000, 0);
    rwsky_dma_open_packet(1, 0);
    DIntr();
    owner->uses++;
    EIntr();
    if (++buffer[1] == 1)
        rwsky_dma_register_buffer(buffer);
    return 1;
}
