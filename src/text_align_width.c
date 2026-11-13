/* text_align_width 0x1b1fd8: the width a line has from the pen's x under an alignment mode: 0 to the clip's right
 * edge, 1 back to the clip's left edge, 2 twice the nearer side (so a centred line stays inside the clip), any other
 * mode the clip's whole width. The pen comes in as the 2-short record text_layout copies from the pen globals, and
 * only its x is used (verified from the words: the argument is spilled whole and read back with lh). */
#include "text.h"

int text_align_width(TextPos pos, int mode)
{
    switch (mode) {
    case 0:
        return text_clip_right - pos.x;
    case 1:
        return pos.x - text_clip_left;
    case 2: {
        int left = (pos.x - text_clip_left) * 2;
        int right = (text_clip_right - pos.x) * 2;
        return left < right ? left : right;
    }
    }
    return text_clip_right - text_clip_left;
}
