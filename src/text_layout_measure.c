/* text_layout_measure 0x1b1f30: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * empty-text test is the while condition inside an if (*text != 0) guard with start = text after it, and the
 * overflow test is if (limit < word) with the take-the-word arm first).
 * How much of `text` fits a line of `limit`
 * pixels: adds words' widths into *width; returns where the next line starts
 * (a word that does not fit but would fit alone starts it; one wider than the
 * line is taken whole). */
#include "text.h"

char *text_layout_measure(char *text, unsigned short limit, unsigned short *width, float scale)
{
    unsigned short word;
    char *start;
    int total;

    *width = 0;
    if (*text != 0) {
        start = text;
        while (*text != 0) {
            text = text_measure_words(text, &word, 0, scale);
            total = *width + word;
            if (limit < total) {
                if (limit < word) {
                    *width = word;
                    return text;
                }
                return start;
            }
            *width = total;
            start = text;
        }
    }
    return text;
}
