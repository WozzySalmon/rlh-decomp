/* actor_sound_slots_stop 0x1954f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stops every sound (sound_stop_matching with owner 0, category 0x265 = any, no fade) and clears the
 * playing-track count; called when a state is left (verified from the disassembly). */
#include "sound.h"

OWN(0x410114, int sound_track_count);   /* sound.h names it */

void actor_sound_slots_stop(void)
{
    sound_stop_matching(0, 613, 0.0f);
    sound_track_count = 0;
}
