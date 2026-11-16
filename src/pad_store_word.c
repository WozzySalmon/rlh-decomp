/* pad_store_word 0x1ab9a8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores a word through a pointer (verified). */
#include "input.h"

void pad_store_word(int *p, int value)
{
    *p = value;
}
