/* text_align_width 0x1b1fd8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the clip's
 * edges are read through the text_clip record and the cases are written in the original's block order 0, 2, 1).
 * The width a line has from the pen's x under an alignment mode: 0 to the clip's right edge,
 * 1 back to the clip's left edge, 2 twice the nearer side (so a centred line stays inside the clip), any other
 * mode the clip's whole width. The pen comes in as the 2-short record text_layout copies from the pen globals, and
 * only its x is used (verified from the words: the argument is spilled whole and read back with lh). */
#include "text.h"

/* The original reads the clip's edges from a built address (lui + lh, and no load in a branch delay slot), not
 * gp-relative as text.h's text_clip.left / text_clip.right compile: reading them through the 8-byte text_clip
 * record gives the original's words (verified by the match). */

int text_align_width(TextPos pos, int mode)
{
    /* the cases are in the original's block order: 0, 2, 1 */
    switch (mode) {
    case 0:
        return text_clip.right - pos.x;
    case 2: {
        int left = (pos.x - text_clip.left) * 2;
        int right = (text_clip.right - pos.x) * 2;
        return left < right ? left : right;
    }
    case 1:
        return pos.x - text_clip.left;
    }
    return text_clip.right - text_clip.left;
}
