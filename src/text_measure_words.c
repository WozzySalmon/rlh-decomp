/* text_measure_words 0x1b1ab0: measures the word at `text` (the advances of
 * its characters x scale, truncated each) into *width, then the spaces after
 * it (8 x scale each). With measure_trailing_spaces the spaces are added as
 * they are passed and the end of the spaces is returned; without, one space
 * is added and the character after the word's end is returned. */
#include "text.h"

char *text_measure_words(char *text, unsigned short *width, int measure_trailing_spaces, float scale)
{
    char *end;

    *width = 0;
    while (*text != ' ' && *text != 0) {
        *width += (int)((float)text_code_advance(*text) * scale);
        if (*text != 0)
            text++;
    }
    end = text;
    while (*text == ' ') {
        if (measure_trailing_spaces)
            *width += (int)(scale * 8.0f);
        if (*text != 0)
            text++;
    }
    if (measure_trailing_spaces)
        return text;
    *width += (int)(scale * 8.0f);
    return *end != 0 ? end + 1 : end;
}
