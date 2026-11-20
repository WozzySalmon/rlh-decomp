/* text_set_clip 0x1b10f0: UNCHECKED (match_check.py: NO MATCH, 17 words differ, ours 32 words, original 34; the
 * edges are written through a pointer to the clip record, so GCC keeps the record copy after them (the original's
 * order, and so its behaviour: the plain globals let the scheduler move the copy's load above the edge stores,
 * which swap_check.py showed changes the copy); the pointer is kept in v0, where the original stores each edge
 * through a built address (lui at); 2026-11-20: was a forced match, its empty asm dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: written.
 * Sets the text clip rectangle from a framebuffer
 * rectangle (top, left, bottom, right), scaling the two x edges by 0.8 into
 * the text space, then keeps the 8 bytes as the clip the text layout clips
 * its quads against. */
#include "text.h"

OWN(0x4103f8, short text_clip_top);
OWN(0x410400, short text_clip_saved_top);

void text_set_clip(int top, int left, int bottom, int right)
{
    TextClipState *clip = (TextClipState *)&text_clip_top;

    clip->top = top;
    clip->bottom = bottom;
    clip->left = (short)((float)(short)left * 0.8f);
    clip->right = (short)((float)(short)right * 0.8f);
    *(TextClipState *)&text_clip_saved_top = *clip;
}
