/* sound_slot_count 0x156298: How many sounds are in group `slot`; 0 before sound is set up (verified).
 * Written this way to match: the arms are written with the early return first (if (sound_bank != 0) return count;
 * return 0;) so GCC branches to the out-of-line return 0. */
#include "sound.h"

int sound_slot_count(int slot)
{
    if (sound_bank != 0)
        return sound_groups[slot].count;
    return 0;
}
