/* tweaker_read_string 0x1e1270: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * sscanf "%s" into out, steps the pointer by strlen(out) and over white space after; returns sscanf's result
 * (verified). */
#include "tweaker.h"
#include "system.h"

int tweaker_read_string(char **cursor, char *out)
{
    int result;

    result = sscanf(*cursor, "%s", out);
    *cursor += strlen(out);
    while (TWEAKER_IS_SPACE(**cursor))
        (*cursor)++;
    return result;
}
