/* bolt_node_write_draw_params 0x185050: UNCHECKED (match_check.py: NO MATCH, 84 word(s) differ, ours 69 words,
 * original 84; the original joins the closing word with one pcpyld and reloads dma_cursor from the global for each
 * push, where ours keeps the cursor in a local; the earlier attempt reached 64 words with the MAKE128 shape, see
 * research/replay-match/results/r122.md).
   Writes the bolt draw packet at the DMA cursor: a GIF tag word, two of the constant quads (chosen by whether bit 3 of the mode, which the clippers' state may add, is set) and a closing word of the mode bits; draw_word_a is 0x20 when draw_mode is 3, else cleared (verified). The cursor is a local here and goes back to dma_cursor at the end: the original never touches $t3, which the game copies into the packet, while advancing dma_cursor after every push made GCC keep its address in that register. */
#include "bolt.h"
#include "renderware.h"
#include "shadow.h"

void bolt_node_write_draw_params(void *object)
{
    unsigned int mode = ((unsigned char *)object)[0x28] & 7;
    unsigned long long *cursor = dma_cursor;
    BoltQuad *tables;

    cursor[0] = 0;
    cursor[1] = 0x6c0303fd01000404ULL;
    cursor += 2;
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        *(BoltQuad *)cursor = bolt_draw_tables[2];
        cursor += 2;
        tables = &bolt_draw_tables[3];
    } else {
        *(BoltQuad *)cursor = bolt_draw_tables[0];
        cursor += 2;
        tables = &bolt_draw_tables[1];
    }
    *(BoltQuad *)cursor = *tables;
    cursor += 2;
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 0x20;
    cursor[0] = mode;
    cursor[1] = ((unsigned long long)draw_word_b << 32) | draw_word_a;
    cursor += 2;
    dma_cursor = cursor;
}
