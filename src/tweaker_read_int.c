/* tweaker_read_int 0x1e1108: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * sscanf "%d" from the script text, steps the pointer 4 characters (fixed, not by the number's length: verified
 * from the words) and over white space, returns the value. */
#include "tweaker.h"

int tweaker_read_int(char **cursor)
{
    int value;

    sscanf(*cursor, "%d", &value);
    *cursor += 4;
    while (TWEAKER_IS_SPACE(**cursor))
        (*cursor)++;
    return value;
}
