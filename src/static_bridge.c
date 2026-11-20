/* static_bridge 0x182fe8: UNCHECKED (match_check.py: NO MATCH, 215 words differ, ours 384 words, original 396;
 * without the register pins and the ordering asms the packet building's registers and order differ from +0x4 on
 * (not looked into further: a large difference, left for the matching pass); its sibling static_node_instance: 16
 * words differ (ours 26 words, original 26: the -17 and the packet tag are built around the saves in another
 * order); 2026-11-20: was a forced match, its 65 register pins and 27 empty asms dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: Rebuilt the colour/scale quads as the original's one-block MMI packs with
 * pinned float and GPR registers; matched the hidden 27-word sibling as a static body; copied
 * bolt_node_write_draw_params' fresh table addresses and arm cursor; pinned the flags, mode, draw-word and
 * transfer halves, kept one index byte local, and used do/while(0) to place the two alignment pads..
 * Writes the static overlay's DMA packet for one material instance.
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

/* overlay.h names them; the original reaches them gp-relative, so they are this file's own for the match build */
OWN(0x410090, RwV2d static_overlay_a);
OWN(0x410098, RwV2d static_overlay_b);
OWN(0x4100a0, int static_overlay_c);
OWN(0x4100a4, int static_overlay_alpha);
OWN(0x4100a8, int static_overlay_d);

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* 128-bit words of the packet. GCC has no operator that joins two 64-bit halves (the game's code used a pcpyld
 * macro, as gs_push_alpha_1 does). The joined word is pinned to $2, the register the original keeps it in at its
 * pushes (verified: every pcpyld in it writes v0 except where v0 and v1 hold live values). */
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { u128 _w; MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
/* The pushes after the mode read join into a1 in the original ($5), not the $2 the earlier ones use. */
#define PUSH_PAIR_A1(LO, HI) do { u128 _w; MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_HI_A1(HI) do { u128 _w; MAKE128_LOW0(_w, (u64)(HI)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)
#define PUSH_PACKED(W) do { *((u128 *)dma_cursor)++ = (W); } while (0)

/* The original's MMI pack of one float quad: the values d and b are moved to a GPR pair and pexew'd (the value ends
 * in the register's upper half), then c and a are moved into the same pair's low halves and ppacw joins both into the
 * quad word, which C then stores (the original's sq). GCC 2.9 has no operator for mfc1/pexew/ppacw, so they are the
 * two asm blocks (pcpyld would take two more words); everything else, the scaling and the store, stays in C. */
/* The game's own float-quad pack, one asm block with the four mul.s inside (owner, 2026-11-15: the original's
 * source evidently was one block, the same registers and load order at every pack site). The caller pins the four
 * values to $f3/$f2/$f1/$f0 (a/b/c/d), the factors to $f7/$f6 (k/ka) and the pack's word/pair to $2/$3. The block
 * reads d and b first (the 0.0019700117-scaled alpha and green), then c and a (verified: every one of the pack
 * sites, fx_mat_bridge +0x394 and bolt_node_render +0x274 word for word). */
#define PACK_QUAD(W, T, VA, VB, VC, VD, K, KA) \
    __asm__ volatile("mul.s $f5,%5,%7\n\tmul.s $f4,%3,%6\n\tmfc1 %0,$f5\n\tmfc1 %1,$f4\n\t" \
                     "pexew %0,%0\n\tpexew %1,%1\n\t" \
                     "mul.s $f5,%4,%6\n\tmul.s $f4,%2,%6\n\tmfc1 %0,$f5\n\tmfc1 %1,$f4\n\t" \
                     "ppacw %0,%0,%1" \
                     : "=&r"(W), "=&r"(T) : "f"(VA), "f"(VB), "f"(VC), "f"(VD), "f"(K), "f"(KA) : "$f4", "$f5")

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
    unsigned int bits; unsigned int idx_byte;
    unsigned int *gs_word;
    unsigned int flags;
    char *shared;
    int ref;
    BridgeDmaBuffer *owner;
    int *buffer;
    int size;
    int i;
    unsigned int mode;
    BoltQuad *tables;
    u128 *arm_cursor;
    u128 *next;

    instance = arg;
    { unsigned int pkt = 0x88000501;
       rwsky_dma_open_packet(pkt, -17); }
    /* the packet's tag: 14 loops of one register, then the tag words (inferred: the GS packet layout) */
    PUSH_PAIR(0x1000000e, 0);
    { unsigned long long t = 0x10000003ULL; unsigned int u = 0x1000404; quad.w[2] = u; quad.d[0] = t; }
    quad.w[3] = 0x6c0303cd;
    PUSH_QUAD(&quad);
    /* the VU's constants word and 0x41 (open) */
    quad.d[1] = 0x41;
    quad.d[0] = 0x2020400000000000ULL;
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
{ int c254 = 254; instance[0x47] = c254;  }
    /* the VU1 code's parameters: the clipping and test registers (inferred: the tag names register 1) */
{ u64 big; u64 z; u128 w; big = 0x6c0103fa01000404ULL;  z = 0; MAKE128(w, big, z); PUSH_PACKED(w); }
    draw_alpha_flag = instance[0x47] != 0xff;
    if (draw_alpha_flag | draw_state_a) {
        unsigned long long mask = 0x40;
        draw_state_bits |= mask;
    } else {
        unsigned long long mask = ~0x40ULL;
        draw_state_bits &= mask;
    }
    gs_word = &draw_gs_quad[1];
    {
    unsigned int mask;
    mask = 0xfc007fff;
    *gs_word &= mask;
    }
    /* ModelInstance.draw_type is the byte at +0x29 */
    *gs_word |= (((unsigned int)draw_state_bits | instance[0x29]) & 0x7ff) << 15;
    PUSH_QUAD(gs_word - 1);
    /* the material's colours: the four bytes at +0x44, the last at the alpha scale 0.00197 (verified: the mul.s
     * constants, and 255.00002 for the instance's colour below) */
    { u64 z;
    { u64 hb = 0x6c0103fb01000404ULL; u128 wb;
      z = 0;
      __asm__ volatile("pcpyld %0, %1, %2" : "=r"(wb) : "r"(hb), "r"(z)); PUSH_PACKED(wb); }
    {
        float k, alpha_k;
        float a44, a45, a46, a47;
        u128 word;
        unsigned int pair;
        unsigned char c0;
        unsigned char c1, c2, c3;

        k = 0.0039215689f;
        c0 = ((unsigned char *)instance)[0x44];
        alpha_k = 0.0019700117f;
        c1 = ((unsigned char *)instance)[0x46];
        c2 = ((unsigned char *)instance)[0x45];
        c3 = ((unsigned char *)instance)[0x47];
        a44 = c0;
        a46 = c1;
        a45 = c2;
        a47 = c3;
        PACK_QUAD(word, pair, a44, a45, a46, a47, k, alpha_k);
        PUSH_PACKED(word);
    }
    { u64 hc = 0x6c0103fc01000404ULL; u128 wc;
      __asm__ volatile("pcpyld %0, %1, %2" : "=r"(wc) : "r"(hc), "r"(z)); PUSH_PACKED(wc); }
    shades = *(float **)((char *)instance + 0x3c);
    /* the instance's colour quad: the scale goes into the word unmoved, the three colour floats are scaled by
     * 255.00002 (verified: the words at +0x34c..+0x390, one mfc1/pexew/ppacw pack, in this register order) */
    {
        float k = 255.00002f;
        float c, a, b, d;
        u128 word;
        unsigned int pair;

        c = shades[2];
        a = shades[0];
        b = shades[1];
        d = *(float *)((char *)instance + 0x1c);   /* ModelInstance.scale */
        __asm__ volatile("mul.s $f5,%2,%5\n\tmfc1 %0,%4\n\tmfc1 %1,$f5\n\tpexew %0,%0\n\tpexew %1,%1\n\t"
                         "mul.s $f6,%3,%5\n\tmul.s $f5,%6,%5\n\tmfc1 %0,$f6\n\tmfc1 %1,$f5\n\tppacw %0,%0,%1"
                         : "=&r"(word), "=&r"(pair) : "f"(b), "f"(c), "f"(d), "f"(k), "f"(a) : "$f5", "$f6");
        PUSH_PACKED(word);
    }
    {
    {
        unsigned char raw = *(unsigned char *)((char *)instance + 0x28);  /* ModelInstance.draw_flags */
        u64 c = 0x6c0303fd01000404ULL;
        u128 w;
                mode = raw & 7;
        __asm__ volatile("pcpyld %0, %1, %2" : "=r"(w) : "r"(c), "r"(z));
        PUSH_PACKED(w);
    }
    }
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        BoltQuad *first;
        first = &bolt_draw_tables[2];
        arm_cursor = (u128 *)dma_cursor;
        next = arm_cursor + 1;
        *arm_cursor = *(u128 *)first;
        dma_cursor = (unsigned long long *)next;
        do { tables = &bolt_draw_tables[3]; } while (0);
    } else {
        BoltQuad *first;
        first = &bolt_draw_tables[0];
        arm_cursor = (u128 *)dma_cursor;
        next = arm_cursor + 1;
        *arm_cursor = *(u128 *)first;
        dma_cursor = (unsigned long long *)next;
        do { tables = &bolt_draw_tables[1]; } while (0);
    }
    {
        *next = *(u128 *)tables;
        next++;
        dma_cursor = (unsigned long long *)next;
    }
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 32;
    { u128 _w;
      unsigned long wb = draw_word_b;
      u64 _hi = ((u64)wb << 32) | draw_word_a;
      __asm__ volatile("pcpyld %0, %2, %1" : "=r"(_w) : "r"(mode), "r"(_hi));
      *((u128 *)dma_cursor)++ = _w; }
    }
    flags = *(unsigned char *)((char *)instance + 0x28);   /* ModelInstance.draw_flags */
    { unsigned int m10 = 0x10, m8 = 8;
      unsigned int b10 = flags & m10, b8 = flags & m8;
      bits = b8 | b10; }
    { unsigned int m20 = 0x20;
      unsigned int b20 = flags & m20, b2 = bits >> 2;
      idx_byte = b2 | (b20 >> 5); ((ModelInstance *)instance)->texture_index = idx_byte;
       }
    shared = ((ModelInstance *)instance)->shared_record;
    {
    unsigned int old_ref = draw_dma_ref;
    { unsigned int idx = ((unsigned char)idx_byte & 0xff) << 2;
      unsigned int base = *(unsigned int *)(shared + 0x24);
      ref = *(int *)(idx + base); }
    if (old_ref != ref) do {
        u64 refword = (u64)ref << 32;
        { u64 c = 0x50000000; refword |= c; }
        { u128 _w;
          __asm__ volatile("pcpyld %0, %2, %1" : "=r"(_w) : "r"(refword), "r"(0UL));
          *((u128 *)dma_cursor)++ = _w; }
        draw_dma_ref = ref;
    } while (0);
    }
    /* the buffer the packet is counted in (verified: the two loads, the use count and the address) */
    owner = **(BridgeDmaBuffer ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    /* the transfer: the buffer's address with 0x50000000, and the mesh's word at shared+0x20 with 0x02000000 in
     * the high half and 0x03000000 beside it (verified: the words; meaning open) */
    {
        unsigned int b2;
        u64 lo;
        u64 hi;
        u64 b3;
        u64 c500;
        u64 addr = (u64)*(unsigned int *)(buffer + 2);
        b2 = 0x02000000;
        b3 = 0x03000000;
        hi = ((u64)(unsigned int)(*(int *)(shared + 0x20) | (unsigned int)b2) << 32) | b3;
        c500 = 0x50000000;
        lo = ((u64)addr << 32) | c500;
        PUSH_PAIR_A1(lo, hi);
    }
    { u64 big = 0xf0000000ULL; u64 z = 0;
      u128 w; MAKE128(w, z, big); PUSH_PACKED(w); }
    rwsky_dma_open_packet(1, 0);
    DIntr();
    { int uses; uses = buffer[0] + 1; buffer[0] = uses; }
    EIntr();
    {
        int one;
        one = 1;
        if (++buffer[1] == one)
            rwsky_dma_register_buffer(buffer);
    }
    return 1;
}

/* static_node_instance 0x183618 (no export entry: the export folds it into static_bridge's range, so it is written
 * here, right after it, and compared as part of it). Material callback slot 4 of the static overlay's node
 * (static_pipeline_build): for each of the mesh's count entries (the word at +4 of the instance's mesh record)
 * writes a 16-byte quad of static_overlay_a.x, static_overlay_a.y, static_overlay_b.y, static_overlay_b.y into
 * the array *out_array points at; returns 1 (verified from the words; roles open). */
int static_node_instance(void *instance, float **out_array)
{
    unsigned int i = 0;
    unsigned int count;
    float *base;
    float *p4;
    float *p12;
    count = *(unsigned int *)(((ModelInstance *)instance)->mesh_record + 4);
    base = *out_array;
    if (count == 0)
        goto out;
    p12 = base + 3;
    p4 = base + 1;

    do {
        p12[-3] = static_overlay_a.x;
        base += 4;
        i++;
        p4[0] = ((float *)&static_overlay_a)[1];
        p4[1] = ((float *)&static_overlay_b)[1];
        p4 = base + 1;
        p12[0] = ((float *)&static_overlay_b)[1];
        p12 += 4;
    } while (i < count);
out:
    return 1;
}
