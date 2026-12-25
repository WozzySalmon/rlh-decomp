/* text_set_clip 0x1b10f0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since each edge is a
 * global of its own and an empty macro (a debug stub) stands before the record is copied).
 * Sets the text clip rectangle from a framebuffer rectangle (top, left, bottom, right), scaling the two x edges by
 * 0.8 into the text space, then keeps the 8 bytes as the clip the text layout clips its quads against. */
#include "text.h"
#include "system.h"

OWN(0x4103f8, TextClipState text_clip);
OWN(0x410400, TextClipState text_clip_saved);

void text_set_clip(int top, int left, int bottom, int right)
{
    text_clip.top = top;
    text_clip.left = (short)((float)(short)left * 0.8f);
    text_clip.bottom = bottom;
    text_clip.right = (short)((float)(short)right * 0.8f);
    DEBUG_STUB();
    text_clip_saved = text_clip;
}
