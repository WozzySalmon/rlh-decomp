/* text_measure_height 0x1b22b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * The height in pixels of `text` wrapped to
 * `width`: the line height for each line. */
#include "text.h"

int text_measure_height(char *text, int width)
{
    unsigned short line;
    char *next;
    int height = 0;

    while (*text != 0) {
        next = text_layout_measure(text, width, &line, 1.0f);
        height += text_line_height();
        text = next;
    }
    return height;
}
