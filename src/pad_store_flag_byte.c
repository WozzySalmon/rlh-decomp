/* pad_store_flag_byte 0x1ab9b0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stores 0xff (as a word) through the pointer when the flag is nonzero, else 0 (the port's note; verified from the words). */
#include "input.h"

void pad_store_flag_byte(int *p, int flag)
{
    if (flag)
        *p = 255;
    else
        *p = 0;
}
