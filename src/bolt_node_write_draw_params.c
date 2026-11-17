/* bolt_node_write_draw_params 0x185050: UNCHECKED (match_check.py: NO MATCH, 58 words differ, ours 85 words,
 * original 84; the 8-byte alignment nop the original has before the second clipper test is missing here, which
 * shifts every word from +0x5c on by one, the two push arms keep the table in a0 and the cursor in v1 where the
 * original has them the other way round, and the closing word's low half is zero-extended here by dsll32/dsrl32
 * where the original's andi result goes straight into the pcpyld).
   Writes the bolt draw packet at the DMA cursor: a GIF tag word, two of the constant quads (chosen by whether bit 3
 * of the mode, which the clipper state may add, is set) and a closing word of the mode bits; draw_word_a is 0x20
 * when draw_mode is 3, else cleared (verified). The two clipper tests are the original's || / && shape: the first
 * test's then-arm is the beql delay slot's ori, and its branch lands past the second test (verified: the words).
 * The 128-bit words are joined with pcpyld, which GCC has no operator for, so the game's macro is written out (as
 * gs_push_alpha_1 and bolt_node_render do). The two nudges: the packet word pinned to v1 and the tag to a0 put the
 * first pcpyld in the original's registers, and the empty asm after it keeps the clipper load below the push, as
 * the original's is (the allocator gives v0/a0 with plain locals). The empty asm before each table assignment is a
 * scheduling fence: without it cc1 merges the two arms' first push into one shared block and builds the second
 * table as the first plus 16, which the original does not do. */
#include "bolt.h"
#include "renderware.h"
#include "shadow.h"

typedef unsigned long long u64;

/* 128-bit words of the packet (GCC has no operator that joins two 64-bit halves). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define MAKE128_LOW0(ret, hi) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(0UL))
#define PUSH_PAIR(LO, HI) do { u128 _w; MAKE128(_w, (u64)(HI), (u64)(LO)); *((u128 *)dma_cursor)++ = _w; } while (0)
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)

void bolt_node_write_draw_params(void *object)
{
    register u128 word asm("$3");                 /* nudge: the original's packet word is in v1 and its tag in a0 */
    register unsigned long long tag asm("$4");    /* nudge: plain locals put them in v0 and a0 instead */
    BoltQuad *tables;
    unsigned int mode;

    mode = ((unsigned char *)object)[0x28] & 7;
    tag = 0x6c0303fd01000404ULL;
    MAKE128(word, tag, 0);
    *((u128 *)dma_cursor)++ = word;
    __asm__ __volatile__("" ::: "memory");        /* nudge: keeps the clipper load below the push, as the original's */
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PUSH_QUAD(&bolt_draw_tables[2]);
        tables = &bolt_draw_tables[3];
        __asm__ __volatile__("");                 /* nudge: keeps this arm's first push out of a merged block */
    } else {
        PUSH_QUAD(&bolt_draw_tables[0]);
        tables = &bolt_draw_tables[1];
        __asm__ __volatile__("");                 /* nudge: the same, for the other arm */
    }
    PUSH_QUAD(tables);
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 0x20;
    PUSH_PAIR(mode, ((u64)draw_word_b << 32) | draw_word_a);
}
