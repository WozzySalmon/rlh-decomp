/* beam_pool_clear 0x1c56b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * zeroes the 32 beams, 0x6400 bytes at 0x38c4c0 (verified from the words and the port's note). */
#include "fx.h"
#include "system.h"

void beam_pool_clear(void)
{
    memset(beams, 0, sizeof(beams));
}
