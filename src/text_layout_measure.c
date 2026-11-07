/* text_layout_measure 0x1b1f30: how much of `text` fits a line of `limit`
 * pixels: adds words' widths into *width; returns where the next line starts
 * (a word that does not fit but would fit alone starts it; one wider than the
 * line is taken whole). */
#include "text.h"

char *text_layout_measure(char *text, unsigned short limit, unsigned short *width, float scale)
{
    unsigned short word;
    char *start = text;
    char *next;
    int total;

    *width = 0;
    if (*text == 0)
        return text;
    for (;;) {
        next = text_measure_words(text, &word, 0, scale);
        total = *width + word;
        if (limit < total) {
            if (limit >= word)
                return start;
            *width = word;
            return next;
        }
        *width = total;
        if (*next == 0)
            return next;
        start = next;
        text = next;
    }
}
