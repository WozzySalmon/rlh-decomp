/* text_align_width 0x1b1fd8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the clip's
 * edges are read at their literal addresses (so no load fills a branch delay slot) and the cases are written in
 * the original's block order 0, 2, 1).
 * The width a line has from the pen's x under an alignment mode: 0 to the clip's right
 * edge, 1 back to the clip's left edge, 2 twice the nearer side (so a centred line stays inside the clip), any other
 * mode the clip's whole width. The pen comes in as the 2-short record text_layout copies from the pen globals, and
 * only its x is used (verified from the words: the argument is spilled whole and read back with lh). */
#include "text.h"

/* The original reads the clip's edges at their absolute addresses (lui + lh, and no load in a branch delay slot),
 * not gp-relative as text.h's text_clip_left / text_clip_right compile in the match build: a literal address gives the original's words
 * (inferred: cc1 then fills no branch delay slot with the load; verified only by the match). */
#define TEXT_CLIP_LEFT_READ (*(short *)0x4103fa)    /* include/text.h: text_clip_left */
#define TEXT_CLIP_RIGHT_READ (*(short *)0x4103fe)   /* include/text.h: text_clip_right */

int text_align_width(TextPos pos, int mode)
{
    /* the cases are in the original's block order: 0, 2, 1 */
    switch (mode) {
    case 0:
        return TEXT_CLIP_RIGHT_READ - pos.x;
    case 2: {
        int left = (pos.x - TEXT_CLIP_LEFT_READ) * 2;
        int right = (TEXT_CLIP_RIGHT_READ - pos.x) * 2;
        return left < right ? left : right;
    }
    case 1:
        return pos.x - TEXT_CLIP_LEFT_READ;
    }
    return TEXT_CLIP_RIGHT_READ - TEXT_CLIP_LEFT_READ;
}
