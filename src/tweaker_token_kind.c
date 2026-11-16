/* tweaker_token_kind 0x1e10a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Classifies the first character of a tweaker script token: ';' 0, '=' 1, '{' 2, '}' 3, white space 5 (ctype table
 * bit 8), else 4 (verified from the words). */
#include "tweaker.h"

int tweaker_token_kind(const char *text)
{
    char c = *text;

    if (c == ';')
        return 0;
    if (c == '=')
        return 1;
    if (c == '{')
        return 2;
    if (c == '}')
        return 3;
    return ((ctype_flags + 1)[c] & 8) ? 5 : 4;
}
