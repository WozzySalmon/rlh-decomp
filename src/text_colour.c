/* text_colour 0x169d30: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Fills a colour record with (203, 145, 48, 255) when `selected` is 0, else (88, 240, 76, 255). */
#include "ui_draw.h"

void text_colour(unsigned char *out, int selected)
{
    if (selected == 0) {
        out[0] = 203;
        out[1] = 145;
        out[2] = 48;
    } else {
        out[0] = 88;
        out[1] = 240;
        out[2] = 76;
    }
    out[3] = 255;
}
