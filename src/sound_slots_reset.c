/* sound_slots_reset 0x155708: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Points active_sounds[i] at the 24-byte pool records (verified), clears the playing-sound count and the
 * voice-over handle, zeroes the 32 sound groups (0x180 bytes) and clears each group's duck (verified). */
#include "sound.h"
#include "system.h"

OWN(0x40f9bc, int voice_over_handle);   /* sound.h names it */
OWN(0x40f9b8, int active_sound_count);

void sound_slots_reset(void)
{
    int i, j;

    voice_over_handle = 0;
    active_sound_count = 0;
    for (i = 74; i >= 0; i--)
        active_sounds[i] = (ActiveSound *)sound_slot_pool[i];
    memset(sound_groups, 0, 384);
    for (j = 31; j >= 0; j--)
        sound_groups[j].duck = 0;
}
