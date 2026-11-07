/* sound_slot_count 0x156298: how many sounds are in group `slot`; 0 before sound is set up (verified). */
#include "sound.h"

int sound_slot_count(int slot)
{
    if (sound_bank == 0)
        return 0;
    return sound_groups[slot].count;
}
