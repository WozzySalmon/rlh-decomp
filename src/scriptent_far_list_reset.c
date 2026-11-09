/* scriptent_far_list_reset 0x102cb0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Empties the far-actor candidate list: zeroes its count (0x40f544) and its 18 eight-byte entries (a tail call of
 * memset) (verified: disassembly). */
#include "scriptent.h"
#include "mem.h"

void scriptent_far_list_reset(void *scratch)
{
    far_list_count = 0;
    memset(far_list, 0, sizeof far_list);
}
