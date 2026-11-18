/* bolt_node_write_draw_params 0x185050: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * arm's cursor was pinned to a0 for the shared push and an empty asm output on each arm's first table pointer gave
 * the second table a fresh lui/addiu in the branch delay slot).
 * Writes the bolt draw packet at the DMA cursor: a GIF tag word, two of the
 * constant quads (chosen by whether bit 3 of the mode, which the clipper state may add, is set) and a closing word
 * of the mode bits; draw_word_a is 0x20 when draw_mode is 3, else cleared (verified). The two clipper tests are the
 * original's || / && shape: the first test's then-arm is the beql delay slot's ori, and its branch lands past the
 * second test (verified: the words). The 128-bit words are joined with pcpyld, which GCC has no operator for, so
 * the game's macro is written out (as gs_push_alpha_1 and bolt_node_render do).
 * The nudges: the packet word pinned to v1 and the tag to a0 put the first pcpyld in the original's registers; the
 * empty asm after it keeps the clipper load below the push; the clipper load, mode and both table pointers are
 * pinned to the original's registers. The arm cursor pinned to a0 survives the join and is reused by the shared
 * push. In each arm an empty asm output on the first table pointer stops cc1 reusing its high half for the second
 * address. The pointer's empty asm output is tied to the pointer, so the asm emits no instruction; that stops
 * cc1 reusing its high half for the second address. The do/while(0) around the assignment supplies the 8-byte
 * alignment nop after that arm. */
#include "bolt.h"
#include "renderware.h"
#include "shadow.h"

typedef unsigned long long u64;

/* 128-bit words of the packet (GCC has no operator that joins two 64-bit halves). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_RAW(LO, HI) do { u128 _w; MAKE128(_w, (HI), (LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_PAIR(LO, HI) do { u128 _w; MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)

void bolt_node_write_draw_params(void *object)
{
    register u128 word asm("$3");                 /* nudge: the original's packet word is in v1 and its tag in a0 */
    register unsigned long long tag asm("$4");    /* nudge: plain locals put them in v0 and a0 instead */
    register int ts asm("$3");                     /* nudge: clipper load in v1 */
    register BoltQuad *tables asm("$3");          /* nudge: table base in v1 */
    register u128 *arm_cursor asm("$4");          /* nudge: the arm's push cursor stays in a0 through the join */
    register unsigned int mode asm("$6");
    register unsigned int raw asm("$2");        /* nudge: mode in a2 through the whole function */

    raw = ((unsigned char *)object)[0x28];
    mode = raw & 7;
    tag = 0x6c0303fd01000404ULL;
    MAKE128(word, tag, 0);
    {
        register unsigned long long *cursor asm("$2");
        cursor = dma_cursor;
        *((u128 *)cursor)++ = word;
        dma_cursor = cursor;
    }
    __asm__ __volatile__("" ::: "memory");        /* nudge: keeps the clipper load below the push, as the original's */
    ts = true_ts_clipper;
    do {
        if ((ts != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4))) mode |= 8;
    } while (0);
    if (mode & 8) {
        register BoltQuad *first asm("$3");
        first = &bolt_draw_tables[2];
        arm_cursor = (u128 *)dma_cursor;
        *arm_cursor++ = *(u128 *)first;
        dma_cursor = (unsigned long long *)arm_cursor;
        __asm__ __volatile__("");
        /* nudge: the tied output reads first, and emits no instruction. */
        __asm__ __volatile__("" : "=r"(first) : "0"(first));
        do { tables = &bolt_draw_tables[3]; } while (0);
    } else {
        register BoltQuad *first asm("$3");
        first = &bolt_draw_tables[0];
        arm_cursor = (u128 *)dma_cursor;
        *arm_cursor++ = *(u128 *)first;
        dma_cursor = (unsigned long long *)arm_cursor;
        __asm__ __volatile__("");
        /* nudge: the tied output reads first, and emits no instruction. */
        __asm__ __volatile__("" : "=r"(first) : "0"(first));
        do { tables = &bolt_draw_tables[1]; } while (0);
    }
    {
        register u128 *next asm("$5");
        next = arm_cursor + 1;
        __asm__ __volatile__("" ::: "memory");
        *arm_cursor = *(u128 *)tables;
        __asm__ __volatile__("" ::: "memory");
        dma_cursor = (unsigned long long *)next;
    }
    __asm__ __volatile__("" ::: "memory");
    {
        int dm = draw_mode;
        draw_word_a = 0;
        if (dm == 3)
            draw_word_a = 0x20;
    }
    {
        register u64 hi asm("$4");
        register u128 last asm("$3");
        register unsigned long wb asm("$2");
        wb = draw_word_b;
        {
            register unsigned long wa asm("$3");
            u64 shifted;
            wa = draw_word_a;
            shifted = (u64)wb << 32;
            __asm__ __volatile__("" : "=r"(shifted) : "0"(shifted));
            hi = shifted | wa;
        }
        MAKE128(last, hi, mode);
        *((u128 *)dma_cursor)++ = last;
    }
}
