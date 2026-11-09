/* sound_stop_all_and_queue 0x155e08: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Stops all sounds (streams kept when a0 is nonzero: the argument is passed as `a0 == 0`) and resets the sound
 * slots (verified from the words). */
#include "sound.h"
#include "screen.h"
#include "level.h"

void sound_stop_all_and_queue(int a0)
{
    sound_stop_all(a0 == 0);
    sound_slots_reset();
}
