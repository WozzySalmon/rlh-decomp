/* sound_unload_level_bank 0x15fb90: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees the level sound bank (verified: disassembly): if flags bit 6 (a level bank is loaded) is set, clears
 * it, frees the samples table (sfx_bank.samples) and clears the pointer. Returns 0. */
#include "sound.h"

int sound_unload_level_bank(void)
{
    if ((sound_system.flags >> 6) & 1) {
        sound_system.flags = (int)sound_system.flags & -65;
        sound_free(sfx_bank.samples);
        sfx_bank.samples = 0;
    }
    return 0;
}
