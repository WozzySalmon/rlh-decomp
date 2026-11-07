/* text_measure_height 0x1b22b0: the height in pixels of `text` wrapped to
 * `width`: the line height for each line. */
#include "text.h"

int text_measure_height(char *text, unsigned short width)
{
    unsigned short line;
    int height = 0;

    if (*text != 0) {
        do {
            text = text_layout_measure(text, width, &line, 1.0f);
            height += text_line_height();
        } while (*text != 0);
    }
    return height;
}
