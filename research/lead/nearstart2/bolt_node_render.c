/* bolt_node_render 0x1851a0: the bolt pipeline node's render callback (slot 5): it opens the bolt's DMA packet and
 * writes: the A+D tag word; the three constant quads (a two-word A+D pair, the GIF register pair's data built from
 * two 64-bit constants, and the camera's view window with the object word); the 0x6c0103fa GIF tag with the alpha
 * flag and draw_state_bits (bit 6) update; the GS quad with the instance's draw type; the 0x3fb tag and the
 * instance's four colour bytes scaled to 0-1 (the alpha by another factor); the 0x3fc tag and the vector at the
 * instance's +0x3c scaled to 0-255 with the instance's scale; then bolt_node_write_draw_params' own quads. Last it
 * refers to the object's data word in the packet when that changed, writes the buffer's address pair and the
 * closing word, closes the packet, counts a use of the buffer (with interrupts off) and counts its reference.
 * The packet word order and the constants are from the disassembly (verified); the roles of the object word at
 * 0x4100c0 and of the buffer's fields after +0x18 are open. The original packs the two float quads with mfc1 /
 * pexew / ppacw, which this compiler cannot emit from C, so they are four float stores here (as fx_static_node_render).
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
#define PUSH_PACKED(W) do { *((u128 *)dma_cursor)++ = (W); } while (0)

/* The original's MMI pack of one float quad (mul.s / mfc1 / pexew / mfc1 / mfc1 / ppacw around four mul.s).
 * PACK_PAIR1 takes the values the first pair of mfc1s reads (the 4th and 2nd of the quad), PACK_PAIR2 the second
 * pair (the 3rd and 1st). */
#define PACK_PAIR1(W, T, D, B) __asm__ volatile("mfc1 %0, %2\n\tmfc1 %1, %3\n\tpexew %0, %0\n\tpexew %1, %1" : "=&r"(W), "=&r"(T) : "f"(D), "f"(B))
#define PACK_PAIR1B(W, T, D, B, X, Y) __asm__ volatile("mfc1 %0, %2\n\tmfc1 %1, %3\n\tpexew %0, %0\n\tpexew %1, %1" : "=&r"(W), "=&r"(T) : "f"(D), "f"(B), "f"(X), "f"(Y))
#define PACK_PAIR2(W, T, C, A) __asm__ volatile("mfc1 %0, %2\n\tmfc1 %1, %3\n\tppacw %0, %0, %1" : "+r"(W), "+r"(T) : "f"(C), "f"(A))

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
    int flags;
    BoltBufferOwner *owner;
    int *buffer;
    unsigned int *gs_word;

    rwsky_dma_open_packet(0x88000501, -16);
    PUSH_PAIR(0x1000000d, 0);                      /* the A+D tag: 13 packet words follow */
    quad.w[2] = 0x1000404;
    quad.d[0] = 0x10000002;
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
    if (draw_alpha_flag | draw_state_a)
        draw_state_bits |= 0x40;
    else
        draw_state_bits &= ~0x40;
    gs_word = &draw_gs_quad[1];
    *gs_word &= 0xfc007fff;
    *gs_word |= (((unsigned int)draw_state_bits | instance->draw_type) & 0x7ff) << 15;
    PUSH_QUAD(gs_word - 1);
    PUSH_HI(0x6c0103fb01000404ULL);
    {
        /* nudge: the original's colour quad is one mfc1 / pexew / ppacw word, its values in $f0-$f3, its two
         * factors in $f6/$f7 and its two products in $f5/$f4 (verified against the original's +0x274): without
         * the pins this compiler puts every product in the register of the value it multiplies. */
        register float k asm("$f7") = 0.0039215689f;
        register float ka asm("$f6") = 0.0019700117f;
        register float va asm("$f3"), vb asm("$f2"), vc asm("$f1"), vd asm("$f0");
        register float p5 asm("$f5"), p4 asm("$f4");
        register u128 word asm("$2");
        register unsigned int pair asm("$3");

        va = ((unsigned char *)instance)[0x44];
        vc = ((unsigned char *)instance)[0x46];
        vb = ((unsigned char *)instance)[0x45];
        vd = ((unsigned char *)instance)[0x47];
        p5 = vd * ka;
        p4 = vb * k;
        PACK_PAIR1B(word, pair, p5, p4, va, vc);
        p4 = va * k;     /* written in this order: the original's second pair of mul.s comes out a then c */
        p5 = vc * k;
        PACK_PAIR2(word, pair, p5, p4);
        *((u128 *)dma_cursor)++ = word;
    }
    PUSH_HI(0x6c0103fc01000404ULL);
    {
        float *data = *(float **)((char *)instance + 0x3c);

        /* nudge: the same quad shape for the vector and scale: values $f0 (scale) - $f3, one factor $f4, the
         * products $f5 and $f6 (verified against the original's +0x2f0). */
        register float kf asm("$f4") = 255.00002f;
        register float vx asm("$f2"), vy asm("$f1"), vz asm("$f3"), vd asm("$f0");
        register float p5 asm("$f5"), p6 asm("$f6");
        register u128 word asm("$2");
        register unsigned int pair asm("$3");

        vx = data[0];
        vy = data[1];
        vz = data[2];
        vd = instance->scale;
        __asm__ volatile("" : : "f"(vz), "f"(vx), "f"(vy), "f"(vd));   /* nudge: the original loads all four before its first mul.s */
        p5 = vy * kf;
        PACK_PAIR1(word, pair, vd, p5);
        p5 = vx * kf;    /* written in this order: the original's mul.s comes out z then x */
        p6 = vz * kf;
        PACK_PAIR2(word, pair, p6, p5);
        *((u128 *)dma_cursor)++ = word;
    }
    bolt_node_write_draw_params(instance);
    flags = instance->draw_flags;
    ((unsigned char *)instance)[0x2b] = (flags & 8) >> 2 | (flags & 0x10) >> 2 | (flags & 0x20) >> 5;
    shared = *(char **)((char *)instance + 4);
    ref = *(int *)(*(char **)(shared + 0x24) + (((unsigned char *)instance)[0x2b] << 2));
    if (draw_dma_ref != ref) {
        PUSH_PAIR(((u64)(unsigned int)ref << 32) | 0x50000000, 0);
        draw_dma_ref = ref;
    }
    owner = **(BoltBufferOwner ***)((char *)instance + 0x30);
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
