/* sound_load_level_bank 0x15fb18: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Loads a level's sound bank by name (verified: disassembly): -2 if the name is null; unloads the previous
 * level bank when the sample table is set; loads the new one into sfx_bank with sound_load_bank (-6 if that
 * fails) and sets flags bit 6. Returns 0. */
#include "sound.h"

int sound_load_level_bank(const char *name)
{
    if (name == 0)
        return -2;
    if (sfx_bank.samples != 0)
        sound_unload_level_bank();
    if (sound_load_bank(name, &sfx_bank) == 0)
        return -6;
    sound_system.flags |= 0x40;
    return 0;
}
