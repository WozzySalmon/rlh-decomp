/* tweaker_skip_line 0x1e1320: Advances the script pointer past the next newline (verified). */
#include "tweaker.h"

void tweaker_skip_line(char **cursor)
{
    char c;

    do {
        c = *(*cursor)++;
    } while (c != '\n');
}
