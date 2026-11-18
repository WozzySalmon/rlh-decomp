/* fx_pipeline_node_render 0x180930: UNCHECKED (match_check.py: NO MATCH, 151 words differ, ours 631 words,
 * original 631; packet-constant pins, a cached atomic pointer read after the memset, &ortho after the LTM calls;
 * the table arms still reload dma_cursor where the original forwards a0, so the mode pair and the tails shift).
 * What r1833 changed, each free-built
 * and measured: (1) MAKE128 now lists the low half first, `pcpyld %0, %2, %1`, as bolt_node_write_draw_params
 * does, so a packed word coalesces with its low half (the tails' `pcpyld v0,v1,v0`) as the original's does; the
 * head push keeps the other order through PUSH_PAIR_HI, whose word coalesces with its high half (a0, the zero).
 * (2) the mode pair is pushed through a local cursor pinned to a0, which makes cse read dma_cursor there (as the
 * original does at +0x6cc) and leaves a0, one word later, as the three tails' base, so their stores sit at
 * offsets 0, 16, 32, 48, 64 off a0 like the original's. (3) one extra reference to draw_regs_a raises its
 * global-alloc priority so it takes t2: the hoisted load block at +0x2c0 is now word for word the original's
 * (the hoisted draw_mode and draw_word_b already held t5/t6). r1896 added the r1884 packet-constant pins
 * (the bone tag, the GS mask, the mode byte and tag, the reference and texture pushes and the buffer close),
 * a cached atomic pointer read after the memset (the original's load is also after the call), and &ortho built after
 * the two RwFrameGetLTM calls. r1906 moved that load past the memset (155 to 151) and removed the two volatile byte
 * casts, which changed no word with the surrounding no-op asms in place. Two more no-code nudges were dropped after
 * measuring them individually. What is left is register choice: the two table arms still read dma_cursor again at
 * their end where the original forwards the arm's a0 into the shared push, so the mode pair and the tails sit about
 * three words late (most of the remaining count is that shift). Several shapes that carried a0 across the join were
 * built and measured; each lost more words elsewhere, so they were kept out.
 * Material callback slot 5 of the effects pipelines' nodes: builds the VU1 packet of one effects-material object (verified from the words, roles inferred).
 * It opens a DMA packet sized for the object (20 quads, and 4 per bone plus 1 when the atomic is skinned: the instance's word at +0x2c is the mesh's own data), then pushes: a cnt tag; a header quad; the colour quad (the material's four colour bytes as floats); three rows of the camera-relative matrix (the atomic's orthonormalised world matrix times the transposed 3x3 of the camera's, its flags word replaced by the material's first word); for a skinned atomic the bone matrices; then the draw state: the alpha flag and draw_state_bits (bit 6), the GS quad with the instance's draw type, the instance's colour bytes scaled to 0-1 (alpha by another factor), its vector scaled to 0-255 and its scale, the clipper-dependent mode quads (as bolt_node_write_draw_params), and one of three tails picked by the instance's word at +0x40; last it refers to the mesh's texture data in the packet when that changed, closes the packet and counts a use of the buffer. Returns 1.
 * The 128-bit words are built with a pcpyld macro (GCC has no operator that joins two 64-bit halves, as gs_push_alpha_1 does); a zero quad is a plain 128-bit zero store, which this compiler builds with por (verified).
 * The draw mode is pinned to a2 ($6), &ortho to $18, the table source, the alpha flag and one colour byte to v1 and the
 * bone loop's first lq to v0; each was measured alone and still changes words. The pins r1694 put on data ($19), &m ($20),
 * atomic_ltm ($17) and the float quads' word/pair are gone: with this length and register order they changed no word.
 * The packet's two float quads are the original's mfc1 / pexew / ppacw packs, written as two short asm blocks around the C
 * scaling (PACK_PAIR1/2: this compiler has no operator for the MMI pack) with the values, the factors and the products pinned
 * to the original's float registers; the pack at +0x4f8 and the one at +0x590 are word for word the original's (verified).
 */
#include "renderware.h"
#include "model_instance.h"
#include "overlay.h"
#include "bolt.h"
#include "shadow.h"
#include "system.h"
#include "movie_queue.h"

typedef unsigned long long u64;

/* 128-bit words of the packet. GCC has no operator that joins two 64-bit halves (the game's code used a pcpyld macro, as gs_push_alpha_1 does). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { u128 _w; MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
/* The same join with the halves listed the other way round: this form lets the word coalesce with the high half,
 * which the head push's pcpyld does (a0 = the zero half). */
#define PUSH_PAIR_HI(LO, HI) do { u128 _w; __asm__ volatile("pcpyld %0, %1, %2" : "=r"(_w) : "r"((u64)(HI)), "r"((u64)(LO))); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)
#define PUSH_QVAL(V) do { *((u128 *)dma_cursor)++ = (V); } while (0)

/* The float quads of the packet: the original packs four float words into one register with mfc1 / pexew / ppacw,
 * which this compiler has no operator for (verified: the original's pack at +0x4f8 is mfc1 v0 / mfc1 v1 / pexew /
 * pexew / mfc1 / mfc1 / ppacw around four mul.s). PACK_PAIR1 takes the values the first pair of mfc1s reads (the
 * 4th and 2nd of the quad), PACK_PAIR2 the second pair (the 3rd and 1st). */
#define PACK_PAIR1(W, T, D, B) __asm__ volatile("mfc1 %0, %2\n\tmfc1 %1, %3\n\tpexew %0, %0\n\tpexew %1, %1" : "=&r"(W), "=&r"(T) : "f"(D), "f"(B))
#define PACK_PAIR2(W, T, C, A) __asm__ volatile("mfc1 %0, %2\n\tmfc1 %1, %3\n\tppacw %0, %0, %1" : "=&r"(W), "=&r"(T) : "f"(C), "f"(A), "0"(W), "1"(T))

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

int fx_pipeline_node_render(void *instance_arg)
{
    ModelInstance *instance = instance_arg;
    RpAtomic *atomic = instance->atomic;
    RpGeometry *geometry = atomic->geometry;
    int extra = 0;
    unsigned int bones = 0;
    void *skin;
    int quads;
    FxQuad head;
    RwMatrix m;
    RwMatrix ortho;
    float *data;
    float *bone;
    RwMatrix *camera_ltm;
    RwMatrix *atomic_ltm;
    int i;
    register unsigned int mode asm("$6");   /* nudge: the original keeps the draw mode in a2 from the colour quad on */
    register BoltQuad *src asm("$3");   /* nudge: the original's table push source is in v1 */
    unsigned char flags;
    char *shared;
    int ref;
    FxBufferOwner *owner;
    int *buffer;
    unsigned int *gs_word;
    register unsigned int alpha asm("$3");   /* nudge: the alpha flag lands in v1, as the original has it */
    unsigned char c0;
    register unsigned char c1 asm("$3"), c2 asm("$6"), c3 asm("$5");   /* nudge: the colour quad's byte reads */
    RwMatrix *pm;
    RpAtomic *atomic_head;
    register RwMatrix *po asm("$18");

    skin = *(void **)((char *)geometry + rp_skin_geometry_offset);
    if (*(void **)((char *)instance + 0x2c) == (char *)instance->mesh + (instance->mesh->record_offset + 16)) {
        bones = RpSkinGetNumBones(skin);
        extra = bones * 4 + 1;
    }
    quads = extra + 20;
    asm("" : "=&r"(quads) : "0"(quads));   /* nudge: keep quads' addiu first */
    rwsky_dma_open_packet(0x88000501, -(extra + 23));
    if (quads != 0)
        PUSH_PAIR_HI((unsigned int)(quads | 0x10000000), 0);
    pm = &m;
    memset(pm, 0, 64);
    atomic_head = instance->atomic;
    asm volatile("" ::: "$16");   /* nudge: allocation around the plugin-data call */
    data = fx_material_plugin_data(atomic_head);
    head.w[0] = 0;
    head.w[1] = 0;
    asm volatile("" ::: "memory");   /* nudge: keep the two zero stores ahead of the constant stores */
    head.w[2] = 0x01000101;
    head.w[3] = 0x6c0403cc;
    PUSH_QUAD(&head.q);
    atomic_ltm = RwFrameGetLTM(atomic_head->frame);
    camera_ltm = RwFrameGetLTM(((RwCamera *)render_camera)->frame);
    po = &ortho;
    RwMatrixOrthoNormalize(po, atomic_ltm);
    m.right.x = camera_ltm->right.x;
    m.right.y = camera_ltm->up.x;
    m.right.z = camera_ltm->at.x;
    m.up.x = camera_ltm->right.y;
    m.up.y = camera_ltm->up.y;
    m.up.z = camera_ltm->at.y;
    m.at.x = camera_ltm->right.z;
    m.at.y = camera_ltm->up.z;
    m.at.z = camera_ltm->at.z;
    RwMatrixMultiply(pm, po, pm);
    *(float *)&m.flags = data[0];
    head.f[0] = ((unsigned char *)data)[4];
    head.f[1] = ((unsigned char *)data)[5];
    head.f[2] = ((unsigned char *)data)[6];
    head.f[3] = ((unsigned char *)data)[7];
    PUSH_QUAD(&head.q);
    PUSH_QUAD((BoltQuad *)&m.right);
    PUSH_QUAD((BoltQuad *)&m.up);
    PUSH_QUAD((BoltQuad *)&m.at);
    if (extra != 0) {
        bone = rw_skin_compute_bone_matrices(atomic, skin);
        PUSH_PAIR(0, ((u64)(unsigned int)((((bones << 2) & 0xff) << 16) | 0x6c0002cc) << 32) | 0x01000404);
        for (i = 0; i < bones; i++, bone += 16) {
            register u128 q0 asm("$2") = *(u128 *)(bone + 0);   /* nudge: the bone loop's first lq lands in v0 */
            u128 q1 = *(u128 *)(bone + 4);
            u128 q2 = *(u128 *)(bone + 8);
            u128 q3 = *(u128 *)(bone + 12);
            PUSH_QVAL(q0);
            PUSH_QVAL(q1);
            PUSH_QVAL(q2);
            PUSH_QVAL(q3);
        }
    }
    { register u64 hi asm("$3"); hi = 0x6c0103fa01000404ULL; PUSH_HI(hi); }
    /* nudge: one no-op asm shifts the pseudo numbers so the bone loop's draw_state_a and draw_regs_a
     * loads land in the original's t3 and t2. Five more were dropped: they changed no word. */
    asm volatile("");
    alpha = ((unsigned char *)instance)[0x47] != 0xff;
    draw_alpha_flag = alpha;
    if (alpha | draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40ULL;
    gs_word = &draw_gs_quad[1];
    { register unsigned int mask asm("$2") = 0xfc007fff;   /* nudge: the gs mask is built in v0 */
      *gs_word &= mask; }
    *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
    PUSH_QUAD(gs_word - 1);
    PUSH_HI(0x6c0103fb01000404ULL);
    {
        /* nudge: the original's colour quad is one mfc1 / pexew / ppacw word, its values in $f0-$f3, its two
         * factors in $f6/$f7 and its two products in $f5/$f4 (verified against the original's +0x4f8) : without
         * the pins this compiler puts every product in the register of the value it multiplies. */
        register float k asm("$f7"), ka asm("$f6");
        register float va asm("$f3"), vb asm("$f2"), vc asm("$f1"), vd asm("$f0");
        register float p5 asm("$f5"), p4 asm("$f4");
        u128 word;
        unsigned int pair;
        k = 0.0039215689f;
        c0 = ((unsigned char *)instance)[0x44];
        asm volatile("");   /* nudge: the original reads byte 0x44 before the second factor */
        ka = 0.0019700117f;
        asm volatile("");   /* nudge */
        c1 = ((unsigned char *)instance)[0x46];
        c2 = ((unsigned char *)instance)[0x45];
        c3 = ((unsigned char *)instance)[0x47];
        va = c0;
        __asm__ volatile("" : : "f"(va));   /* nudge: the original reads the four bytes 0x44, 0x46, 0x45, 0x47 */
        vc = c1;
        vb = c2;
        vd = c3;
        __asm__ volatile("" : : "f"(va), "f"(vc), "f"(vb), "f"(vd));
        p5 = vd * ka;
        p4 = vb * k;
        PACK_PAIR1(word, pair, p5, p4);
        p4 = va * k;     /* written in this order: the original's second pair of mul.s comes out a then c */
        p5 = vc * k;
        PACK_PAIR2(word, pair, p5, p4);
        *((u128 *)dma_cursor)++ = word;
    }
    PUSH_HI(0x6c0103fc01000404ULL);
    {
        /* nudge: the same quad shape for the vector and scale: values $f0 (scale) - $f3, one factor $f4, the
         * products $f5 and $f6 (verified against the original's +0x584). The vector pointer is a fresh local: the
         * original loads it into a caller-saved register (verified: lw v0,60(s5)), not into the plugin data's s3. */
        float *vec = *(float **)((char *)instance + 0x3c);
        register float kf asm("$f4") = 255.00002f;
        register float vx asm("$f2"), vy asm("$f1"), vz asm("$f3"), vd asm("$f0");
        register float p5 asm("$f5"), p6 asm("$f6");
        u128 word;
        register unsigned int pair asm("$3");
        vx = vec[0];
        vy = vec[1];
        vz = vec[2];
        vd = instance->scale;
        __asm__ volatile("" : : "f"(vz), "f"(vx), "f"(vy), "f"(vd));   /* nudge: and all four before its first mul.s */
        p5 = vy * kf;
        PACK_PAIR1(word, pair, vd, p5);
        p5 = vx * kf;    /* written in this order: the original's mul.s comes out z then x */
        p6 = vz * kf;
        PACK_PAIR2(word, pair, p6, p5);
        *((u128 *)dma_cursor)++ = word;
    }
    asm volatile("" ::: "$2");   /* nudge: move the mode byte mask */
    { register unsigned char df asm("$2");   /* nudge: byte in v0, mask into a2 */
      df = instance->draw_flags; mode = df & 7; }
    /* nudge: the mode tag's high half lands in v1, as the original has it. */
    { register u64 h asm("$3") = 0x6c0303fd01000404ULL; u64 l = 0; u128 w; __asm__ volatile("pcpyld %0, %1, %2" : "=&r"(w) : "r"(h), "r"(l)); *((u128 *)dma_cursor)++ = w; }
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PUSH_QUAD(&bolt_draw_tables[2]);
        src = &bolt_draw_tables[3];
        asm volatile("" : "=r"(src) : "0"(src));   /* nudge: keep the table arms separate */
    } else {
        PUSH_QUAD(&bolt_draw_tables[0]);
        src = &bolt_draw_tables[1];
    }
    PUSH_QUAD(src);
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 32;
    {
        /* nudge: a local cursor for the mode push, pinned to a0: the original reloads dma_cursor here and keeps
         * that base (a0, already +16) for the three tails, whose stores then sit at offsets 0, 16, 32, 48, 64. */
        register u128 *mc asm("$4");
        unsigned int _lo = mode;
        u64 _hi = ((u64)draw_word_b << 32) | draw_word_a;
        u128 _w;
        __asm__ volatile("pcpyld %0, %1, %2" : "=r"(_w) : "r"(_hi), "r"(_lo));
        mc = (u128 *)dma_cursor;
        *mc = _w;
        mc++;
        dma_cursor = (unsigned long long *)mc;
    }
    if (*(int *)((char *)instance + 0x40) != 0) {
        /* nudge: the tail's first packed word lands in v0, as the original has it. */
        { u64 h = 0x5000000400000000ULL; u64 l = 0; register u128 w asm("$2"); __asm__ volatile("pcpyld %0, %1, %2" : "=r"(w) : "r"(h), "r"(l)); *((u128 *)dma_cursor)++ = w; }
        PUSH_PAIR(0x1000000000008003ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
        PUSH_PAIR(draw_regs_c, 20);
        PUSH_PAIR(draw_regs_b, 8);
    } else if ((int)(draw_regs_a & 1)) {
        u128 z = 0;
        asm("" : "=r"(z) : "0"(z));   /* nudge: one register for the arm's two zero quads, as the original's one por */
        asm volatile("" : : "r"(draw_regs_a));   /* nudge: one extra reference raises draw_regs_a's global-alloc priority, so it takes t2 as the original's */
        *((u128 *)dma_cursor)++ = z;
        *((u128 *)dma_cursor)++ = z;
        draw_regs_a &= ~1ULL;
        PUSH_HI(0x5000000200000000ULL);
        PUSH_PAIR(0x1000000000008001ULL, 14);
        PUSH_PAIR(draw_regs_a, 71);
    } else {
        u128 z = 0;
        *((u128 *)dma_cursor)++ = z;
        *((u128 *)dma_cursor)++ = z;
        *((u128 *)dma_cursor)++ = z;
        *((u128 *)dma_cursor)++ = z;
        *((u128 *)dma_cursor)++ = z;
    }
    flags = instance->draw_flags;
    ((unsigned char *)instance)[0x2b] = (flags & 8) >> 2 | (flags & 0x10) >> 2 | (flags & 0x20) >> 5;
    shared = *(char **)((char *)instance + 4);
    ref = *(int *)(*(char **)(shared + 0x24) + ((unsigned char)((unsigned char *)instance)[0x2b] << 2));
    if (draw_dma_ref != ref) {
        PUSH_PAIR(((u64)(unsigned int)ref << 32) | 0x50000000, 0);
        draw_dma_ref = ref;
    }
    owner = **(FxBufferOwner ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    { register u64 lo asm("$4"), hi asm("$3");
      lo = ((u64)owner->address << 32) | 0x50000000;
      hi = ((u64)(unsigned int)(*(int *)(shared + 0x20) | 0x02000000) << 32) | 0x03000000;
      PUSH_PAIR(lo, hi); }
    { register u64 hi asm("$4"); hi = 0xf0000000; PUSH_PAIR(hi, 0); }
    rwsky_dma_open_packet(1, 0);
    DIntr();
    asm volatile("" ::: "$2");   /* nudge: counter register */
    owner->uses++;
    EIntr();
    asm volatile("" ::: "$2");   /* nudge: the counter stays in v1, as the original has it */
    if (++buffer[1] == 1)
        rwsky_dma_register_buffer(buffer);
    return 1;
}
