/* rand_short 0x1cf628: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * A random number from 0 to 0xffff (the low 16 bits of rand). */
#include "rand.h"
#include "system.h"

int rand_short(void)
{
    return rand() & 0xffff;
}
