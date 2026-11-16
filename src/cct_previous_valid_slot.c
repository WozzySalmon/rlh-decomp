/* cct_previous_valid_slot 0x168af8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The previous CCT menu row (adds 3 modulo 4), skipping invalid rows (verified: disassembly). */
#include "cct.h"

int cct_previous_valid_slot(void)
{
    unsigned char slot = cct_screen.slot;

    do {
        slot = (slot + 3) % 4;
    } while (!cct_row_valid[slot]);
    return slot;
}
