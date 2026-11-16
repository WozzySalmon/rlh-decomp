/* cct_next_valid_slot 0x168ab0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The next CCT menu row after the current one (cct_screen.slot), wrapping modulo 4, skipping rows whose
 * cct_row_valid byte is 0 (verified: disassembly). The slot is an unsigned char; % 4 is the signed form. */
#include "cct.h"

int cct_next_valid_slot(void)
{
    unsigned char slot = cct_screen.slot;

    do {
        slot = (slot + 1) % 4;
    } while (!cct_row_valid[slot]);
    return slot;
}
