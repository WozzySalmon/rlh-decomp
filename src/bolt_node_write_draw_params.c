/* bolt_node_write_draw_params 0x185050: writes the bolt draw packet at the DMA cursor: a GIF tag word, two of the constant quads (chosen by whether bit 3 of the mode, which the clippers' state may add, is set) and a closing word of the mode bits; draw_word_a is 0x20 when draw_mode is 3, else cleared (verified). */
#include "bolt.h"
#include "renderware.h"
#include "shadow.h"

void bolt_node_write_draw_params(void *object)
{
    unsigned int mode = ((unsigned char *)object)[0x28] & 7;
    BoltQuad *tables;

    dma_cursor[0] = 0;
    dma_cursor[1] = 0x6c0303fd01000404ULL;
    dma_cursor += 2;
    if ((true_ts_clipper != 0 && !(mode & 4)) || (true_tl_clipper != 0 && (mode & 4)))
        mode |= 8;
    if (mode & 8) {
        *(BoltQuad *)dma_cursor = bolt_draw_tables[2];
        dma_cursor += 2;
        tables = &bolt_draw_tables[3];
    } else {
        *(BoltQuad *)dma_cursor = bolt_draw_tables[0];
        dma_cursor += 2;
        tables = &bolt_draw_tables[1];
    }
    *(BoltQuad *)dma_cursor = *tables;
    dma_cursor += 2;
    draw_word_a = 0;
    if (draw_mode == 3)
        draw_word_a = 0x20;
    dma_cursor[0] = mode;
    dma_cursor[1] = ((unsigned long long)draw_word_b << 32) | draw_word_a;
    dma_cursor += 2;
}
