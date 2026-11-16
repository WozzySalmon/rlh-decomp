/* tweaker_read_float 0x1e11a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * sscanf "%f" from the script text, steps over the word's characters up to white space, then over the white space;
 * returns the value (verified). */
#include "tweaker.h"

float tweaker_read_float(char **cursor)
{
    float value;

    sscanf(*cursor, "%f", &value);
    while (!TWEAKER_IS_SPACE(**cursor))
        (*cursor)++;
    while (TWEAKER_IS_SPACE(**cursor))
        (*cursor)++;
    return value;
}
