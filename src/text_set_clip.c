/* text_set_clip 0x1b10f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Sets the text clip rectangle from a framebuffer
 * rectangle (top, left, bottom, right), scaling the two x edges by 0.8 into
 * the text space, then keeps the 8 bytes as the clip the text layout clips
 * its quads against. */
#include "text.h"

OWN(0x4103f8, short text_clip_top);
OWN(0x410400, short text_clip_saved_top);

void text_set_clip(int top, int left, int bottom, int right)
{
    text_clip_top = top;
    text_clip_bottom = bottom;
    text_clip_left = (short)((float)(short)left * 0.8f);
    text_clip_right = (short)((float)(short)right * 0.8f);
    /* nudge: the copy must stay after the edge stores; without this the
     * scheduler hoists its loads above them. */
    asm volatile("" ::: "memory");
    *(TextClipState *)&text_clip_saved_top = *(TextClipState *)&text_clip_top;
}
