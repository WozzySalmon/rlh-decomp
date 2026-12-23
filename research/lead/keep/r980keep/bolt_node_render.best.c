/* bolt_node_render 0x1851a0: the bolt pipeline node's render callback (slot 5): it opens the bolt's DMA packet and
 * writes: the A+D tag word; the three constant quads (a two-word A+D pair, the GIF register pair's data built from
 * two 64-bit constants, and the camera's view window with the object word); the 0x6c0103fa GIF tag with the alpha
 * flag and draw_state_bits (bit 6) update; the GS quad with the instance's draw type; the 0x3fb tag and the
 * instance's four colour bytes scaled to 0-1 (the alpha by another factor); the 0x3fc tag and the vector at the
 * instance's +0x3c scaled to 0-255 with the instance's scale; then bolt_node_write_draw_params' own quads. Last it
 * refers to the object's data word in the packet when that changed, writes the buffer's address pair and the
 * closing word, closes the packet, counts a use of the buffer (with interrupts off) and counts its reference.
 * The packet word order and the constants are from the disassembly (verified); the roles of the object word at
 * 0x4100c0 and of the buffer's fields after +0x18 are open. Both float quads use the game's own MMI pack
 * (mul.s / mfc1 / pexew / mfc1 / mfc1 / ppacw in one asm block), as the original's source must have.
 * This is the version that matches include/bolt.h's fixed line, `int bolt_node_render(struct ModelInstance *instance);`
 * (the change is proposed for the lead): the original takes its object in a0 and returns 1. */
#include "bolt.h"
#include "renderware.h"
#include "model_instance.h"
#include "system.h"
#include "movie_queue.h"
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
/* The original's MMI pack of one float quad (mul.s / mfc1 / pexew / mfc1 / mfc1 / ppacw around four mul.s).
 * PACK_PAIR1 takes the values the first pair of mfc1s reads (the 4th and 2nd of the quad), PACK_PAIR2 the second
 * pair (the 3rd and 1st). */

/* One quad of the packet, as four words, four floats or two 64-bit halves. */
typedef union BoltPacketQuad {
    unsigned int w[4];
    float f[4];
    unsigned long long d[2];     /* d[0] the low half, d[1] the high */
} BoltPacketQuad;

/* The record the instance's pointer at +0x30 points into (offsets verified; the word the packet uploads at +0x20,
 * the use count at +0x18 and the reference count at +0x1c; roles inferred from the port's draw notes). */
typedef struct BoltBufferOwner {
    char unknown_00[0x18];
    int uses;                    /* +0x18 counted up with interrupts off */
    int count;                   /* +0x1c counted up; the buffer is registered when it turns 1 */
    unsigned int address;        /* +0x20 uploaded in the packet's address pair */
} BoltBufferOwner;

/* The word the packet's view-window quad carries beside the camera's window (0x4100c0, reached gp-relative only
 * here: this file's own data; what it is is open). */
OWN(0x4100c0, unsigned int bolt_object_word);

int bolt_node_render(struct ModelInstance *instance)
{
    BoltPacketQuad quad;
    char *shared;
    int ref;
    unsigned int flags;
    BoltBufferOwner *owner;
    int *buffer;
    unsigned int *gs_word;
    u64 tag;

    __asm__ volatile("" ::: "memory");   /* nudge: the original saves its registers before it builds the call's tag */
    rwsky_dma_open_packet(0x88000501, -16);
    PUSH_PAIR(0x1000000d, 0);                      /* the A+D tag: 13 packet words follow */
    tag = 0x10000002;
    quad.w[2] = 0x1000404;
    quad.d[0] = tag;
    quad.w[3] = 0x6c0203ce;
    PUSH_QUAD(&quad);
    quad.d[1] = 0x414141414141ULL;
    quad.d[0] = 0xc026400000000000ULL;
    PUSH_QUAD(&quad);
    quad.f[0] = ((RwCamera *)render_camera)->view_window_x;
    quad.f[1] = ((RwCamera *)render_camera)->view_window_y;
    quad.w[3] = bolt_object_word;
    quad.w[2] = 0;
    PUSH_QUAD(&quad);
    ((unsigned char *)instance)[0x47] = 254;
    PUSH_HI(0x6c0103fa01000404ULL);
    draw_alpha_flag = ((unsigned char *)instance)[0x47] != 0xff;
    if (draw_alpha_flag | draw_state_a) {
        register unsigned long long mask asm("$2") = 0x40;
        draw_state_bits |= mask;
    } else {
        register unsigned long long mask asm("$2") = ~0x40;
        draw_state_bits &= mask;
    }
    gs_word = &draw_gs_quad[1];
    *gs_word &= 0xfc007fff;
    *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
    PUSH_QUAD(gs_word - 1);
    PUSH_HI(0x6c0103fb01000404ULL);
    {
        /* The colour quad: the game's own pack (one asm block, the four mul.s inside as the original's source had
         * them, owner 2026-11-15). Values $f3/$f1/$f2/$f0 = the instance's bytes 0x44/0x46/0x45/0x47, factors
         * $f7 = 0.0039215689 and $f6 = 0.0019700117, the two products $f5/$f4 (verified: the original's +0x274). */
        register float k asm("$f7");
        register float ka asm("$f6");
        register float va asm("$f3"), vb asm("$f2"), vc asm("$f1"), vd asm("$f0");
        register u128 word asm("$2");
        register unsigned int pair asm("$3");

        unsigned char c0;
        register unsigned char c1 asm("$3"), c2 asm("$6"), c3 asm("$5");

        k = 0.0039215689f;
        c0 = ((unsigned char *)instance)[0x44];
        ka = 0.0019700117f;
        c1 = ((unsigned char *)instance)[0x46];
        c2 = ((unsigned char *)instance)[0x45];
        c3 = ((unsigned char *)instance)[0x47];
        va = c0;
        __asm__ volatile("" : : "f"(va));   /* nudge */
        vc = c1;
        vb = c2;
        vd = c3;
        __asm__ volatile("mul.s $f5,%5,%7\n\tmul.s $f4,%3,%6\n\tmfc1 %0,$f5\n\tmfc1 %1,$f4\n\t"
                         "pexew %0,%0\n\tpexew %1,%1\n\t"
                         "mul.s $f5,%4,%6\n\tmul.s $f4,%2,%6\n\tmfc1 %0,$f5\n\tmfc1 %1,$f4\n\t"
                         "ppacw %0,%0,%1"
                         : "=&r"(word), "=&r"(pair)
                         : "f"(va), "f"(vb), "f"(vc), "f"(vd), "f"(k), "f"(ka)
                         : "$f4", "$f5");
        *((u128 *)dma_cursor)++ = word;
    }
    PUSH_HI(0x6c0103fc01000404ULL);
    {
        float *data = *(float **)((char *)instance + 0x3c);

        /* nudge: the same quad shape for the vector and scale: values $f0 (scale) - $f3, one factor $f4, the
         * products $f5 and $f6 (verified against the original's +0x2f0). */
        register float kf asm("$f4") = 255.00002f;
        register float vx asm("$f2"), vy asm("$f1"), vz asm("$f3"), vd asm("$f0");
        register u128 word asm("$2");
        register unsigned int pair asm("$3");

        vx = data[0];
        vy = data[1];
        vz = data[2];
        vd = instance->scale;
        __asm__ volatile("" : : "f"(vz), "f"(vx), "f"(vy), "f"(vd));   /* nudge: the original loads all four before its first mul.s */
        __asm__ volatile("mul.s $f5,%3,%6\n\tmfc1 %0,%2\n\tmfc1 %1,$f5\n\tpexew %0,%0\n\tpexew %1,%1\n\t"
                         "mul.s $f6,%5,%6\n\tmul.s $f5,%4,%6\n\tmfc1 %0,$f6\n\tmfc1 %1,$f5\n\tppacw %0,%0,%1"
                         : "=&r"(word), "=&r"(pair)
                         : "f"(vd), "f"(vy), "f"(vx), "f"(vz), "f"(kf)
                         : "$f5", "$f6");
        *((u128 *)dma_cursor)++ = word;
    }
    bolt_node_write_draw_params(instance);
    flags = instance->draw_flags;
    {
        unsigned char b;

        ((unsigned char *)instance)[0x2b] = (flags & 0x10) >> 2 | (flags & 8) >> 2 | (flags & 0x20) >> 5;
        __asm__ volatile("" ::: "memory");   /* nudge */
        b = ((unsigned char *)instance)[0x2b];
        shared = *(char **)((char *)instance + 4);
        ref = (*(int **)(shared + 0x24))[b];
    }
    if (draw_dma_ref != ref) {
        PUSH_PAIR(((u64)(unsigned int)ref << 32) | 0x50000000, 0);
        draw_dma_ref = ref;
    }
    owner = **(BoltBufferOwner ***)((char *)instance + 0x30);
    buffer = &owner->uses;
    {
        register u128 *cursor asm("$2");
        register u64 hi asm("$3");
        register u128 word asm("$3");
        register unsigned int m200 asm("$4") = 0x02000000;
        register unsigned int m300 asm("$5") = 0x03000000;
        register unsigned int m5000 asm("$6") = 0x50000000;
        u64 lo;
        u64 addr = (u64)(unsigned int)buffer[2];
        u64 shifted = addr << 32;
        hi = ((u64)(unsigned int)(*(int *)(shared + 0x20) | m200) << 32) | m300;
        lo = shifted | m5000;
        MAKE128(word, hi, lo);
        cursor = (u128 *)dma_cursor;
        *cursor++ = word;
        dma_cursor = (unsigned long long *)cursor;
    }
    PUSH_PAIR(0xf0000000, 0);
    rwsky_dma_open_packet(1, 0);
    {
        register int uses asm("$3");
        DIntr();
        uses = owner->uses + 1;
        owner->uses = uses;
        EIntr();
    }
    {
        register int one asm("$2") = 1;
        if (++buffer[1] == one)
            rwsky_dma_register_buffer(buffer);
    }
    return 1;
}
