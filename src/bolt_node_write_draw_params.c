/* bolt_node_write_draw_params 0x185050: byte for byte the original's (match_check.py: MATCH, 2026-11-21).
 * Writes the bolt draw packet at the DMA cursor: a GIF tag word, two of the
 * constant quads (chosen by whether bit 3 of the mode, which the clipper state may add, is set) and a closing word
 * of the mode bits; draw_word_a is 0x20 when draw_mode is 3, else cleared (verified). The two clipper tests are the
 * original's || / && shape: the first test's then-arm is the beql delay slot's ori, and its branch lands past the
 * second test (verified: the words). The 128-bit words are joined with pcpyld, which GCC has no operator for, so
 * the game's macro is written out (as gs_push_alpha_1 and bolt_node_render do).
 */
#include "bolt.h"
#include "renderware.h"
#include "shadow.h"

typedef unsigned long long u64;

/* 128-bit words of the packet (GCC has no operator that joins two 64-bit halves). */
typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))
#define PUSH_QUAD(SRC) do { *((u128 *)dma_cursor)++ = *(u128 *)(SRC); } while (0)
/* RenderWare's packet macro shape: function-scope hi/word, block-local lo, and a
 * do { } while (0) around the dma_cursor store (nudge: keeps the cursor store before
 * the clipper check and preserves the 8-byte alignment nop at +0x5c). */
#define ADDTOPKT(_a, _b) { int lo_ = (_b); hi = (_a); MAKE128(word, hi, lo_); \
                         do { *((u128 *)dma_cursor)++ = word; } while (0); }

void bolt_node_write_draw_params(void *object)
{
    u128 word;
    unsigned long hi;
    int mode = ((unsigned char *)object)[0x28] & 7;

    ADDTOPKT(0x6c0303fd01000404ULL, 0);
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        PUSH_QUAD(&bolt_draw_table_2);
        PUSH_QUAD(&bolt_draw_table_3);
    } else {
        PUSH_QUAD(&bolt_draw_table_0);
        PUSH_QUAD(&bolt_draw_table_1);
    }
    {
        int dm = draw_mode;

        draw_word_a = 0;
        if (dm == 3)
            draw_word_a = 32;
    }
    ADDTOPKT(((u64)draw_word_b << 32) | draw_word_a, mode);
}
