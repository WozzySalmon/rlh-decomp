/* tweaker_skip_line 0x1e1320: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Advances the script pointer past the next newline (verified). */
#include "tweaker.h"

void tweaker_skip_line(char **cursor)
{
    char c;

    do {
        c = *(*cursor)++;
    } while (c != '\n');
}
