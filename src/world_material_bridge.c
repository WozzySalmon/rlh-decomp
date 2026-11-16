/* world_material_bridge 0x151820: material callback slot 5 of the world sectors' pipeline (world_matpipe_build):
 * writes one world material's VU1 packet to the GIF packet at dma_cursor and counts a use of its buffer. Returns 1
 * (verified from the words: v0 is set to 1 on both exits; world.h declares the callback void, and so is this
 * definition, the value going out through a pin on $2, a proposal for the lead).
 * The callback gets the pipeline's instance record in a0 (inferred: the record model_instance_setup fills, the same
 * one the effects bridges get).
 * It returns early when the model's name starts with "q_" (verified). Otherwise it selects the material's texture in
 * the PS2 texture cache when it changed, setting draw_state_a when the format is 1 or 5 and bit 4 of draw_state_bits,
 * picks draw_regs_c's blend state and draw_regs_b's two flags from the material's words at +0x54, +0x58 and +0x5c
 * (offsets verified, roles inferred),
 * then opens a packet of 0x12 quads and pushes: the 0x10000012 count tag; a header quad; the material's colour quad
 * and the pushed-then-cleared state quad (the file's two 4-float words, below); a tag; the GS quad with the instance's
 * draw type; a tag; the instance's four colour bytes (the alpha by another factor); a tag; its vector scaled to
 * 0-255 and its scale; a tag; the clipper-dependent mode quads (as bolt_node_write_draw_params); the draw mode word;
 * one of three tails picked by the material pointer; last the reference to the material's texture data when that
 * changed, the buffer's address packet, the packet end, and the close. Roles inferred where marked.
 * The packet's two float quads are one mfc1 / pexew / ppacw quad in the original; this compiler has no operator for
 * it, so they are four float stores here (the same 16 bytes), as in fx_pipeline_node_render. */
#include "world.h"
#include "renderware.h"
#include "model_instance.h"
#include "model.h"
#include "matanim.h"
#include "light.h"
#include "bolt.h"
#include "shadow.h"
#include "movie_queue.h"

typedef unsigned long long u64;

/* 128-bit words of the packet. GCC has no operator that joins two 64-bit halves (the game's code used a pcpyld
 * macro, as gs_push_alpha_1 does). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { u128 _w; MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)
#define PUSH_ZERO() do { u128 _z; _z = 0; *((u128 *)dma_cursor)++ = _z; } while (0)
#define PUSH_FLOATS(X, Y, Z, W) do { float _x = (X), _y = (Y), _z = (Z), _w = (W); float *_f = (float *)dma_cursor; _f[0] = _x; _f[1] = _y; _f[2] = _z; _f[3] = _w; dma_cursor += 2; } while (0)

typedef union WorldQuad {
    unsigned int w[4];
    float f[4];
    BoltQuad q;
} WorldQuad;

/* The buffer record the instance's word at +0x30 points at (offsets verified; the effects bridges declare the same
 * one as FxBufferOwner). */
typedef struct WorldBufferOwner {
    char unknown_00[0x18];
    int uses;                    /* +0x18 counted up with interrupts off */
    int count;                   /* +0x1c */
    unsigned int address;        /* +0x20 */
} WorldBufferOwner;

/* The material-animation state this bridge keeps, reached gp-relative, so of this file (verified: nothing else
 * reads or writes any of it). At load: the state quad is (0, 0, 1, 1) and the colour quad all zeros. */
OWN(0x40f940, WorldQuad world_bridge_state);    /* pushed as a quad, then its first two floats cleared (role open) */
OWN(0x40f950, WorldQuad world_bridge_colour);   /* pushed as the material's colour quad (role open) */
OWN(0x40f968, int world_bridge_colour_tag);     /* with matanim_update_marker it picks the colour quad's two forms (role open) */

int world_material_bridge(void *instance_arg)
{
    ModelInstance *instance = instance_arg;
    WorldQuad head;
    float *vector;
    unsigned int *gs_word;
    int mode;
    void *src;
    unsigned char flags;
    char *shared;
    int ref;
    WorldBufferOwner *owner;
    int *buffer;
    void *texture;
    void *material;

    if (model_name_has_q_prefix(*(void **)(*(char **)((char *)instance + 0x2c) + 8)))
        return 1;
    if (*(void **)((char *)instance + 0x40) != 0)
        rw_sky2_texcache_ensure_resident(**(void ***)((char *)instance + 0x40));
    material = *(void **)((char *)instance + 0x40);
    texture = 0;
    if (material != 0)
        texture = ((RpMaterial *)material)->texture;
    if (texture != draw_last_raster) {
        draw_last_raster = texture;
        draw_state_a = 0;
        if (texture != 0) {
            mode = ((RwRasterInfo *)texture)->format_high & 0xf;
            draw_state_a = (mode == 1) | (mode == 5);
            draw_state_bits |= 0x10;
            rw_sky2_texcache_select_raster(texture, 0);
        } else {
            draw_state_bits &= ~0x10ULL;
        }
    }
    if (draw_state_a)
        draw_regs_a |= 1;
    else
        draw_regs_a &= ~1ULL;
    if (material != 0) {
        switch (*(int *)((char *)material + 0x54)) {
        case 2: mode = 0x60; break;
        case 3: mode = 0x80; break;
        case 4: mode = 0x120; break;
        case 5: mode = 0xc0; break;
        case 6: mode = 0x160; break;
        default: mode = 0;
        }
        draw_regs_c = (draw_regs_c & ~0x1e0ULL) | mode;
        draw_regs_b = 0;
        if (*(int *)((char *)material + 0x58) == 3)
            draw_regs_b = 1;
        if (*(int *)((char *)material + 0x5c) == 3)
            draw_regs_b |= 4;
    }
    rwsky_dma_open_packet(0x88000501, -21);
    PUSH_PAIR(0x10000012, 0);
    head.w[0] = 0;
    head.w[1] = 0;
    head.w[2] = 0x01000101;
    head.w[3] = 0x6c0203ce;
    PUSH_QUAD(&head.q);
    if (world_bridge_colour_tag != 0 && matanim_update_marker == world_bridge_colour_tag) {
        world_bridge_colour.f[0] = 0.0f;
        world_bridge_colour.f[1] = 1.0f;
        world_bridge_colour.f[2] = 0.0f;
        world_bridge_colour.f[3] = 1.0f;
    } else {
        world_bridge_colour.f[3] = 0.0f;
        world_bridge_colour.f[0] = room_ambient_colour[0];
        world_bridge_colour.f[1] = room_ambient_colour[1];
        world_bridge_colour.f[2] = room_ambient_colour[2];
    }
    PUSH_QUAD(&world_bridge_colour.q);
    PUSH_QUAD(&world_bridge_state.q);
    world_bridge_state.f[0] = 0.0f;
    world_bridge_state.f[1] = 0.0f;
    PUSH_HI(0x6c0103fa01000404ULL);
    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;
    if (draw_alpha_flag | draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40ULL;
    gs_word = &draw_gs_quad[1];
    *gs_word &= 0xfc007fff;
    *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
    PUSH_QUAD(draw_gs_quad);
    PUSH_HI(0x6c0103fb01000404ULL);
    PUSH_FLOATS(((unsigned char *)instance)[0x44] * 0.0039215689f, ((unsigned char *)instance)[0x45] * 0.0039215689f, ((unsigned char *)instance)[0x46] * 0.0039215689f, ((unsigned char *)instance)[0x47] * 0.0019700117f);
    PUSH_HI(0x6c0103fc01000404ULL);
    vector = *(float **)((char *)instance + 0x3c);
    PUSH_FLOATS(vector[0] * 255.00002f, vector[1] * 255.00002f, vector[2] * 255.00002f, instance->scale);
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
    if (*(void **)((char *)instance + 0x40) != 0) {
        PUSH_HI(0x5000000400000000ULL);
        PUSH_PAIR(0x1000000000008003ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
        PUSH_PAIR(draw_regs_c, 20);
        PUSH_PAIR(draw_regs_b, 8);
    } else if ((int)(draw_regs_a & 1)) {
        PUSH_ZERO();
        PUSH_ZERO();
        draw_regs_a &= ~1ULL;
        PUSH_HI(0x5000000200000000ULL);
        PUSH_PAIR(0x1000000000008001ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
    } else {
        PUSH_ZERO();
        PUSH_ZERO();
        PUSH_ZERO();
        PUSH_ZERO();
        PUSH_ZERO();
    }
    flags = instance->draw_flags;
    ((unsigned char *)instance)[0x2b] = ((flags & 8) | (flags & 0x10)) >> 2 | (flags & 0x20) >> 5;
    shared = *(char **)((char *)instance + 4);
    ref = *(int *)(*(char **)(shared + 0x24) + ((unsigned char)((unsigned char *)instance)[0x2b] << 2));
    if (draw_dma_ref != ref) {
        PUSH_PAIR(((u64)(unsigned int)ref << 32) | 0x50000000, 0);
        draw_dma_ref = ref;
    }
    owner = **(WorldBufferOwner ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    PUSH_PAIR(((u64)owner->address << 32) | 0x50000000, ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000);
    PUSH_PAIR(0xf0000000, 0);
    rwsky_dma_open_packet(1, 0);
    DIntr();
    owner->uses++;
    EIntr();
    if (++buffer[1] == 1)
        rwsky_dma_register_buffer(buffer);
    return 1;
}
