/* actor_kind_counts_reset 0x18b040: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * limits are indexed limits[i]: the loop optimiser then makes the walking pointer, in the original's registers).
 * Resets the 81 kind limits (kind_limits, 16 bytes each at 0x33d4d0): max 400 and mode 1, except kind 27 (max 8,
 * mode 2) and kind 59 (max 25, mode 2) (verified from the disassembly); the third word of each gets the kind's
 * number (verified; role open). */
#include "actor_create.h"
#include "actor_kind.h"

void actor_kind_counts_reset(void)
{
    KindLimit *limits;
    int i;

    limits = kind_limits;
    for (i = 0; i < 81; i++) {
        if (i == KIND_AMMO_CARTRIDGE) {
            limits[KIND_AMMO_CARTRIDGE].mode = 2;
            limits[KIND_AMMO_CARTRIDGE].max = 8;
        } else if (i == KIND_SHRAPNEL) {
            limits[KIND_SHRAPNEL].mode = 2;
            limits[KIND_SHRAPNEL].max = 25;
        } else {
            limits[i].mode = 1;
            limits[i].max = 400;
        }
        limits[i].kind = i;
    }
}
