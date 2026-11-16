/* static_bridge 0x182fe8: writes the static overlay's DMA packet for one material instance.
 * The original opens a packet (0x88000501, -17) and writes its tag and header words, a size word scaled by a power
 * of two from static_overlay_d (verified: the loop), the size with the overlay's third and fourth arguments, a
 * quad of the overlay's two vectors, then the per-draw constants: the alpha flag and draw_state_bits, the GS
 * state word, the material's four colour bytes scaled into floats, the instance's colour scaled by 255 with its
 * scale, the
 * clipper-dependent mode quads and the mesh's texture reference when it changed. It then closes the packet, counts
 * a use of its buffer and returns 1 (verified: its last word is addiu v0,zero,1). Every packet word, its constants
 * and its place among the others are from the disassembly (verified); what the words mean is inferred from the GS
 * packet format.
 *
 * The argument: the original takes one argument, the material instance, in a0 (verified: daddu s0,a0,zero at the
 * top, and every field it reads is that record's), and include/overlay.h declares `void static_bridge(void)`.
 * No other file's code depends on that declaration: static_pipeline_build only hands the address to
 * RxPipelineNodePS2AllMatSetCallBack, whose callback parameter is a void *. The definition must still match the
 * header, so src/static_bridge.c reads a0 with one move and writes no return value; this version, with the
 * corrected prototype `int static_bridge(void *instance)`, is proposed to the lead (build/pass2/w14/proposal/).
 *
 * The colour and scale quads: the original packs each of them into one register two ints at a time (mfc1, pexew,
 * ppacw), which this compiler has no operator for (fx_mat_bridge and fx_pipeline_node_render are unchecked for
 * the same words). The floats are computed and staged in a local quad here, so the packet gets the same words and
 * the words after those two points shift.
 *
 * Replays: SAME over the six playthrough cases that reach it, 386 of its 423 instructions run. */
#include "renderware.h"
#include "model_instance.h"
#include "overlay.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "movie_queue.h"

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* 128-bit words of the packet. GCC has no operator that joins two 64-bit halves (the game's code used a pcpyld
 * macro, as gs_push_alpha_1 does). The joined word is pinned to $2, the register the original keeps it in at its
 * pushes (verified: every pcpyld in it writes v0 except where v0 and v1 hold live values). */
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { register u128 _w asm("$2"); MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)

/* A 16-byte packet word, 16-byte aligned so the copies are lq/sq as the original's are (verified). */
typedef union BridgeQuad {
    unsigned int w[4];
    float f[4];
    unsigned long long d[2];
    u128 q;
} BridgeQuad;

/* The record the instance's pointer at +0x30 points at (offsets verified from the words; roles inferred). */
typedef struct BridgeDmaBuffer {
    char unknown_00[0x18];
    int uses;                    /* +0x18 counted up with interrupts off (verified use) */
    int count;                   /* +0x1c counted up; at 1 the buffer is registered (verified use) */
    unsigned int address;        /* +0x20 the packet's address, in the word that names the transfer (verified use) */
} BridgeDmaBuffer;

int static_bridge(void *arg)
{
    unsigned char *instance;
    BridgeQuad quad;
    float *shades;
    unsigned int mode;
    unsigned int bits;
    unsigned int *gs_word;
    unsigned int *src;
    unsigned char flags;
    char *shared;
    int ref;
    BridgeDmaBuffer *owner;
    int *buffer;
    int size;
    int i;

    instance = arg;

    rwsky_dma_open_packet(0x88000501, -17);
    /* the packet's tag: 14 loops of one register, then the tag words (inferred: the GS packet layout) */
    PUSH_PAIR(0x1000000e, 0);
    quad.w[2] = 0x1000404;
    quad.d[0] = 0x10000003ULL;
    quad.w[3] = 0x6c0303cd;
    PUSH_QUAD(&quad);
    /* the VU's constants word and 0x41 (open) */
    quad.d[0] = 0x2020400000000000ULL;
    quad.d[1] = 0x41;
    PUSH_QUAD(&quad);
    /* the packet's size: 16 doubled once per static_overlay_d entry (verified: the loop) */
    size = 16;
    for (i = 0; i < static_overlay_d; i++)
        size <<= 1;
    quad.w[0] = size;
    quad.w[1] = 0;
    quad.w[2] = static_overlay_c;
    quad.w[3] = static_overlay_alpha;
    PUSH_QUAD(&quad);
    /* the overlay's two vectors, which static_overlay_draw copied from its arguments (verified: its stores) */
    quad.f[0] = static_overlay_a.x;
    quad.f[1] = static_overlay_a.y;
    quad.f[2] = static_overlay_b.x;
    quad.f[3] = static_overlay_b.y;
    PUSH_QUAD(&quad);
    /* the instance's alpha byte forced to 254, so alpha is drawn (verified: the store, then the flag it sets) */
    instance[0x47] = 254;
    /* the VU1 code's parameters: the clipping and test registers (inferred: the tag names register 1) */
    PUSH_HI(0x6c0103fa01000404ULL);
    draw_alpha_flag = instance[0x47] != 0xff;
    if (draw_alpha_flag | draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40ULL;
    gs_word = &draw_gs_quad[1];
    *gs_word &= 0xfc007fff;
    *gs_word |= (((unsigned int)draw_state_bits | ((ModelInstance *)instance)->draw_type) & 0x7ff) << 15;
    PUSH_QUAD(gs_word - 1);
    /* the material's colours: the four bytes at +0x44, the last at the alpha scale 0.00197 (verified: the mul.s
     * constants, and 255.00002 for the instance's colour below) */
    PUSH_HI(0x6c0103fb01000404ULL);
    quad.f[0] = (float)*(unsigned char *)((char *)instance + 0x44) * 0.0039215689f;
    quad.f[1] = (float)*(unsigned char *)((char *)instance + 0x45) * 0.0039215689f;
    quad.f[2] = (float)*(unsigned char *)((char *)instance + 0x46) * 0.0039215689f;
    quad.f[3] = (float)*(unsigned char *)((char *)instance + 0x47) * 0.0019700117f;
    PUSH_QUAD(&quad);
    PUSH_HI(0x6c0103fc01000404ULL);
    shades = *(float **)((char *)instance + 0x3c);
    quad.f[0] = shades[0] * 255.00002f;
    quad.f[1] = shades[1] * 255.00002f;
    quad.f[2] = shades[2] * 255.00002f;
    quad.f[3] = ((ModelInstance *)instance)->scale;
    PUSH_QUAD(&quad);
    PUSH_HI(0x6c0303fd01000404ULL);
    mode = ((ModelInstance *)instance)->draw_flags & 7;
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PUSH_QUAD(&bolt_draw_tables[2]);
        src = (unsigned int *)&bolt_draw_tables[3];
    } else {
        PUSH_QUAD(&bolt_draw_tables[0]);
        src = (unsigned int *)&bolt_draw_tables[1];
    }
    PUSH_QUAD(src);
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 32;
    PUSH_PAIR(mode, ((u64)draw_word_b << 32) | draw_word_a);
    flags = ((ModelInstance *)instance)->draw_flags;
    bits = (flags & 0x10) | (flags & 0x08);
    instance[0x2b] = bits >> 2 | (flags & 0x20) >> 5;
    shared = *(char **)((char *)instance + 4);
    ref = *(int *)(*(char **)(shared + 0x24) + ((unsigned char)instance[0x2b] << 2));
    if (draw_dma_ref != ref) {
        PUSH_PAIR(((u64)ref << 32) | 0x50000000, 0);
        draw_dma_ref = ref;
    }
    /* the buffer the packet is counted in (verified: the two loads, the use count and the address) */
    owner = **(BridgeDmaBuffer ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    /* the transfer: the buffer's address with 0x50000000, and the mesh's word at shared+0x20 with 0x02000000 in
     * the high half and 0x03000000 beside it (verified: the words; meaning open) */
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
