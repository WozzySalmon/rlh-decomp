/* text_measure_words 0x1b1ab0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since end is set
 * only when !measure_trailing_spaces, next = end + 1 feeds the ternary, and the measure path returns text last).
 * Measures the word at `text` (the advances of its characters x scale, truncated each) into *width, then the
 * spaces after it (8 x scale each). With measure_trailing_spaces the spaces are added as they are passed and the
 * end of the spaces is returned; without, one space is added and the character after the word's end is returned
 * (verified). `end` is set only on the without path, and `next` is `end + 1` for the ternary that closes it
 * (verified: the original's locals and words). */
#include "text.h"

char *text_measure_words(char *text, unsigned short *width, int measure_trailing_spaces, float scale)
{
    char *end;
    char *next;

    *width = 0;
    while (*text != ' ' && *text != 0) {
        *width += (int)((float)text_code_advance(*text) * scale);
        if (*text != 0)
            text++;
    }
    if (!measure_trailing_spaces)
        end = text;
    while (*text == ' ') {
        if (measure_trailing_spaces)
            *width += (int)(scale * 8.0f);
        if (*text != 0)
            text++;
    }
    if (!measure_trailing_spaces) {
        *width += (int)(scale * 8.0f);
        next = end + 1;
        return *end != 0 ? next : end;
    }
    return text;
}
