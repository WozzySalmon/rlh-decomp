/* fx_mat_bridge 0x17f8f8: UNCHECKED (match_check.py: NO MATCH, 292 words differ, ours 551 words, original 553; the break before the dma open's call keeps the prologue the original's; left, the two draw-table arms' src address is a step of the table pointer where the original builds it fresh (lui/addiu), the second push after the arms reloads dma_cursor where the original reuses it, pack1's four byte loads come in another order, and the tail's cursor sits in a2/table registers other than the original's a0/v1).
 * Material callback slot 5 of the effects material node: builds the VU1 packet of one effects-material object (verified from the words, roles inferred). Like fx_pipeline_node_render without the skin: a 20-quad packet (cnt tag; header quad; the colour quad, the material's four colour bytes as floats; three rows of the camera-relative matrix: the atomic's world matrix, its three axes normalised, times the transposed 3x3 of the camera's, with the material's first word and fx_matrix_word in the spare slots), then the draw state (alpha flag, GS quad with the instance's draw type, colour, vector and scale, the clipper-dependent mode quads, one of three tails by the instance's word at +0x40), the reference to the mesh's texture data when it changed, and closes the packet and counts a use of the buffer. Returns 1.
 * The 128-bit words are built with a pcpyld macro (GCC has no operator that joins two 64-bit halves, as gs_push_alpha_1
 * does); the packet's two float quads are packed with mfc1 / pexew / ppacw asm, which this cc1 has no pattern for and
 * the game must have written the same way (verified: the pack blocks at +0x394 and +0x420 are now word for word the
 * original's). The zero quads are one `por rd,zero,zero` each (a plain 128-bit zero store), not a pcpyld pair.
 * The empty asm blocks are compiler barriers and write no instruction: the one before the dma-open call keeps cc1
 * from hoisting the second argument's `li` above the prologue's register saves (the original has him in the jal's
 * delay slot); the ones between the draw-table pushes keep cc1 from cross-jumping the two arms' first pushes into
 * one shared copy (the original has one push per arm). */
#include "renderware.h"
#include "model_instance.h"
#include "overlay.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "movie_queue.h"

typedef unsigned long long u64;

/* 128-bit words of the packet. GCC has no operator that joins two 64-bit halves (the game's code used a pcpyld
 * macro, as gs_push_alpha_1 does). The joined word is pinned to $2: that is the register the original keeps it in
 * at every one of its pushes, and no source form gives it (the allocator prefers the cursor's longer range); the
 * cursor then takes v1, as the original's (verified: the original's pushes are all pcpyld v0 / sq v0,0(v1)). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { register u128 _w asm("$2"); MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_ZERO() do { u128 _z = 0; *((u128 *)dma_cursor)++ = _z; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)
/* The packet's float quads are packed into one 128-bit word with mfc1 / pexew / ppacw, which GCC 2.9 has no
 * operator for (its cc1 has no such pattern; verified: the original's +0x394 and +0x420 blocks). Only the MMI pack
 * is written as asm; the four byte loads and cvt.s.w, the mul.s products, the sq and the cursor store are the
 * compiler's own. Two blocks, not one, because the original's second mul.s pair sits between the packs. The
 * second block's mfc1s overwrite the low word of the registers the first block's pexew left its halves in, which
 * is what ppacw then packs: that is why both blocks name the same two registers. */
#define PACK_PAIR1(W, T, D, B) __asm__ volatile("mfc1 %0, %2\n\tmfc1 %1, %3\n\tpexew %0, %0\n\tpexew %1, %1" \
                                             : "=&r"(W), "=&r"(T) : "f"(D), "f"(B))
#define PACK_PAIR2(W, T, C, A) __asm__ volatile("mfc1 %0, %2\n\tmfc1 %1, %3\n\tppacw %0, %0, %1" \
                                             : "=&r"(W), "=&r"(T) : "f"(C), "f"(A))

/* The record the instance's pointer at +0x30 points at (offsets verified, roles open). */
typedef struct FxBufferOwner {
    char unknown_00[0x18];
    int uses;                    /* +0x18 counted up with interrupts off */
    int count;                   /* +0x1c */
    unsigned int address;        /* +0x20 */
} FxBufferOwner;

typedef union FxQuad {
    unsigned int w[4];
    float f[4];
    BoltQuad q;
} FxQuad;

OWN(0x41006c, int fx_matrix_word);   /* stored in the spare slot of the matrix's up row (verified use; role open) */

int fx_mat_bridge(void *instance_arg)
{
    ModelInstance *instance = instance_arg;
    FxQuad head;
    RwMatrix m;
    RwMatrix ortho;
    float *data;
    RwMatrix *camera_ltm;
    RwMatrix *atomic_ltm;
    unsigned int mode;
    register BoltQuad *src asm("$3");   /* nudge: the original keeps the draw table in v1 and the cursor in a0 */
    unsigned char flags;
    char *shared;
    int ref;
    FxBufferOwner *owner;
    int *buffer;
    RpAtomic *atomic;
    unsigned int *gs_word;
    RwCamera *camera;

    asm volatile("");   /* compiler barrier: without it cc1 hoists the second argument's li above the prologue's saves */
    rwsky_dma_open_packet(0x88000501, -23);
    PUSH_PAIR(0x10000014, 0);
    memset(&m, 0, 64);
    atomic = instance->atomic;
    data = fx_material_plugin_data(atomic);
    head.w[0] = 0;
    head.w[1] = 0;
    head.w[2] = 0x01000101;
    head.w[3] = 0x6c0403cc;
    PUSH_QUAD(&head.q);
    camera = (RwCamera *)render_camera;
    atomic_ltm = RwFrameGetLTM(atomic->frame);
    camera_ltm = RwFrameGetLTM(camera->frame);
    RwV3dNormalize(&ortho.right, &atomic_ltm->right);
    RwV3dNormalize(&ortho.up, &atomic_ltm->up);
    RwV3dNormalize(&ortho.at, &atomic_ltm->at);
    ortho.pos = atomic_ltm->pos;
    m.right.x = camera_ltm->right.x;
    m.right.y = camera_ltm->up.x;
    m.right.z = camera_ltm->at.x;
    m.up.x = camera_ltm->right.y;
    m.up.y = camera_ltm->up.y;
    m.up.z = camera_ltm->at.y;
    m.at.x = camera_ltm->right.z;
    m.at.y = camera_ltm->up.z;
    m.at.z = camera_ltm->at.z;
    RwMatrixMultiply(&m, &ortho, &m);
    *(float *)&m.flags = data[0];
    m.pad1 = fx_matrix_word;
    head.f[0] = ((unsigned char *)data)[4];
    head.f[1] = ((unsigned char *)data)[5];
    head.f[2] = ((unsigned char *)data)[6];
    head.f[3] = ((unsigned char *)data)[7];
    PUSH_QUAD(&head.q);
    PUSH_QUAD((BoltQuad *)&m.right);
    PUSH_QUAD((BoltQuad *)&m.up);
    PUSH_QUAD((BoltQuad *)&m.at);
    PUSH_HI(0x6c0103fa01000404ULL);
    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;
    if (draw_alpha_flag | draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40ULL;
    gs_word = &draw_gs_quad[1];
    *gs_word &= 0xfc007fff;
    *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
    PUSH_QUAD(gs_word - 1);
    PUSH_HI(0x6c0103fb01000404ULL);
    {
        register float k7 asm("$f7") = 0.0039215689f;     /* nudge: the original's registers */
        register float k6 asm("$f6") = 0.0019700117f;     /* nudge */
        register float va asm("$f0"), vb asm("$f2"), vc asm("$f1"), vd asm("$f3");   /* nudge */
        register float p5 asm("$f5"), p4 asm("$f4");      /* nudge */
        register u128 word asm("$2");                     /* nudge */
        register unsigned int pair asm("$3");             /* nudge */

        vd = ((unsigned char *)instance)[0x44];
        vc = ((unsigned char *)instance)[0x46];
        vb = ((unsigned char *)instance)[0x45];
        va = ((unsigned char *)instance)[0x47];
        p5 = va * k6;
        p4 = vb * k7;
        PACK_PAIR1(word, pair, p5, p4);
        p4 = vd * k7;
        p5 = vc * k7;
        PACK_PAIR2(word, pair, p5, p4);
        *((u128 *)dma_cursor)++ = word;
    }
    PUSH_HI(0x6c0103fc01000404ULL);
    {
        register float k asm("$f4") = 255.00002f;         /* nudge */
        register float va asm("$f0"), vb asm("$f1"), vc asm("$f2"), vd asm("$f3");   /* nudge */
        register float p5 asm("$f5"), p6 asm("$f6");      /* nudge */
        register u128 word asm("$2");                     /* nudge */
        register unsigned int pair asm("$3");             /* nudge */
        float *vec = *(float **)((char *)instance + 0x3c);

        vd = vec[2];
        vc = vec[0];
        vb = vec[1];
        va = instance->scale;
        p5 = vb * k;
        PACK_PAIR1(word, pair, va, p5);
        p5 = vc * k;
        p6 = vd * k;
        PACK_PAIR2(word, pair, p6, p5);
        *((u128 *)dma_cursor)++ = word;
    }
    PUSH_HI(0x6c0303fd01000404ULL);
    mode = instance->draw_flags & 7;
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PUSH_QUAD(&bolt_draw_tables[2]);
        asm volatile("");   /* compiler barrier: keeps this arm's push out of a merged block */
        src = &bolt_draw_tables[3];
    } else {
        PUSH_QUAD(&bolt_draw_tables[0]);
        asm volatile("");
        src = &bolt_draw_tables[1];
    }
    PUSH_QUAD(src);
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 32;
    PUSH_PAIR(mode, ((u64)draw_word_b << 32) | draw_word_a);
    if (*(int *)((char *)instance + 0x40) != 0) {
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
        PUSH_PAIR(0, ((u64)(unsigned int)ref << 32) | 0x50000000);
        draw_dma_ref = ref;
    }
    owner = **(FxBufferOwner ***)((char *)instance + 0x30);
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
