/* movie_subtitle_font_load 0x1619f0: UNCHECKED (match_check.py: NO MATCH, 72 words differ, ours 205 words,
 * original 205; the instructions are the original's, but the four stack slots and so every (sp) offset differ -
 * the original's frame is 384 bytes with the space width at 160, tbp at 176, the height at 192 and the data offset
 * at 208 in 16-byte slots, ours 336 with them at 132, 144, 160 and 128 - and our fonts-table base load and the
 * second copy's 8192 add are scheduled in the other order).
 * Loads a subtitle font file into slot `index` of the font table and uploads its image to the GS (verified:
 * disassembly; roles inferred). Reads the header (width, height, point size with a 0x40000000 flag, data size), notes
 * the flag in the slot, allocates the slot's 8192-byte glyph table (64-aligned, in memory layer 1) and copies it from
 * after the image data; unless the flag is set also allocates and copies the 0xc400-byte second table that hangs off
 * the glyph table at +8192 (else clears that pointer). Fills in the slot (tbp, width / 64, log2 of the width and the
 * height, point size, `a2` (the space width), and open) and sends a GIF packet on DMA channel 2 that uploads the image as a PSMT4
 * texture at block `tbp` (BITBLTBUF, TRXPOS, TRXREG, TRXDIR, then the image data by reference), waiting for the
 * VIF1/GIF to go idle. Returns tbp + data_size / 128, the next free block.
 * Two sizes are named locals and the data offset is `volatile` only for the compiler, which otherwise inlines the
 * constant-size copies and keeps the offset in a register (the original calls memcpy and reloads the offset). */
#include "movie.h"
#include "movie_subtitle.h"
#include "dma.h"
#include "mem.h"
#include "save.h"
#include "cutscene.h"
#include "scratchpad.h"
#include "system.h"

int movie_subtitle_font_load(void *font_file, int index, int space_width, int tbp)
{
    SubtitleFontFile *file = font_file;
    unsigned long packet[16];
    int width;
    int height;
    int point_size;
    int data_size;
    volatile int data_end;
    int glyph_bytes = 8192;
    int kerning_bytes = 0xc400;
    SceDmaChan *channel;

    printf("loading font (id=%i, tbp0=%i)\n", index, tbp);
    width = file->width;
    height = file->height;
    point_size = file->point_size;
    if (point_size & 0x40000000) {
        point_size -= 0x40000000;
        movie_subtitle_fonts[index].flat = 1;
    } else {
        movie_subtitle_fonts[index].flat = 0;
    }
    data_size = file->data_size;
    data_end = data_size + 16;
    printf("width=%i, height=%i, pointsize=%i, fontdata_size=%i\n", width, height, point_size, data_size);
    packet[0] = 0x10000006;
    packet[1] = 0;
    packet[2] = 0x1000000000000004UL;
    packet[3] = 14;
    packet[4] = ((unsigned long)tbp << 32) | ((unsigned long)(width / 64) << 48) | (0x14UL << 56);
    packet[5] = 80;
    packet[6] = 0;
    packet[7] = 81;
    packet[8] = ((unsigned long)height << 32) | width;
    packet[9] = 82;
    packet[10] = 0;
    packet[11] = 83;
    packet[12] = (data_size / 16) | 0x8000 | (2UL << 58);
    packet[13] = 0;
    ((int *)packet)[28] = data_size / 16;
    ((int *)packet)[29] = (int)((char *)font_file + 16);
    mem_layer_push(1, 0);
    movie_subtitle_fonts[index].glyphs = mem_alloc_aligned_tracked(64, 8208);
    mem_layer_pop(1);
    memcpy(movie_subtitle_fonts[index].glyphs, (char *)font_file + data_end, glyph_bytes);
    if (movie_subtitle_fonts[index].flat == 0) {
        mem_layer_push(1, 0);
        movie_subtitle_fonts[index].glyphs->kerning = mem_alloc_aligned_tracked(64, 0xc400);
        mem_layer_pop(1);
        memcpy(movie_subtitle_fonts[index].glyphs->kerning, (char *)font_file + 8192 + data_end, kerning_bytes);
    } else {
        movie_subtitle_fonts[index].glyphs->kerning = 0;
    }
    movie_subtitle_fonts[index].point_size = point_size;
    movie_subtitle_fonts[index].tbp = tbp;
    movie_subtitle_fonts[index].width_blocks = width / 64;
    movie_subtitle_fonts[index].log2_width = ceil_log2(width);
    movie_subtitle_fonts[index].log2_height = ceil_log2(height);
    movie_subtitle_fonts[index].closed = 0;
    movie_subtitle_fonts[index].space_width = space_width;
    tbp += data_size / 128;
    channel = sceDmaGetChan(2);
    FlushCache(0);
    sceDmaSend(channel, (void *)((unsigned int)packet & 0xfffffff));
    dma_wait_vif1_gif_idle(0, 0);
    return tbp;
}
