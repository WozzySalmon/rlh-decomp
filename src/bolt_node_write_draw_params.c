/* bolt_node_write_draw_params 0x185050: UNCHECKED (match_check.py: NO MATCH, 83 words differ, ours 71 words,
 * original 84; without the pins the packet word and its tag sit in v0 and a0 where the original has v1 and a0, and
 * GCC builds the 64-bit GIF tag constants once at the start where the original builds them at each store (13 words
 * shorter); 2026-11-20: was a forced match, its 15 register pins and nine empty asms dropped by the owner's rule
 * of 2026-11-19). The forced match's notes: the arm's cursor was pinned to a0 for the shared push and an empty asm
 * output on each arm's first table pointer gave the second table a fresh lui/addiu in the branch delay slot.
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
    u128 word;
    unsigned long long tag;
    int ts;
    BoltQuad *tables;
    u128 *arm_cursor;
    unsigned int mode;
    unsigned int raw;

    raw = ((unsigned char *)object)[0x28];
    mode = raw & 7;
    tag = 0x6c0303fd01000404ULL;
    MAKE128(word, tag, 0);
    {
        unsigned long long *cursor;
        cursor = dma_cursor;
        *((u128 *)cursor)++ = word;
        dma_cursor = cursor;
    }
    ts = true_ts_clipper;
    do {
        if ((ts != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4))) mode |= 8;
    } while (0);
    if (mode & 8) {
        BoltQuad *first;
        first = &bolt_draw_tables[2];
        arm_cursor = (u128 *)dma_cursor;
        *arm_cursor++ = *(u128 *)first;
        dma_cursor = (unsigned long long *)arm_cursor;
        do { tables = &bolt_draw_tables[3]; } while (0);
    } else {
        BoltQuad *first;
        first = &bolt_draw_tables[0];
        arm_cursor = (u128 *)dma_cursor;
        *arm_cursor++ = *(u128 *)first;
        dma_cursor = (unsigned long long *)arm_cursor;
        do { tables = &bolt_draw_tables[1]; } while (0);
    }
    {
        u128 *next;
        next = arm_cursor + 1;
        *arm_cursor = *(u128 *)tables;
        dma_cursor = (unsigned long long *)next;
    }
    {
        int dm = draw_mode;
        if (dm == 3)
            draw_word_a = 0x20;
        else
            draw_word_a = 0;
    }
    {
        u64 hi;
        u128 last;
        unsigned long wb;
        wb = draw_word_b;
        {
            unsigned long wa;
            u64 shifted;
            wa = draw_word_a;
            shifted = (u64)wb << 32;
            hi = shifted | wa;
        }
        MAKE128(last, hi, mode);
        *((u128 *)dma_cursor)++ = last;
    }
}
