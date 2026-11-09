/* sound_reset 0x15ee78: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Resets the sound system (inferred from the calls): -4 if it is not initialised; else stops all sound,
 * rebuilds the soft voice pool with the configured voice count, rebuilds the volume and pitch tables,
 * clears flag bit 1 (0x2) and returns 0. */
#include "sound.h"
#include "screen.h"

int sound_reset(void)
{
    if (!(sound_system.flags & 1))
        return -4;
    sound_stop_all(1);
    soft_voice_pool_destroy();
    soft_voice_pool_create(sound_system.voice_count);
    sound_volume_table_init();
    sound_pitch_table_init();
    sound_system.flags = (int)sound_system.flags & -3;
    return 0;
}
