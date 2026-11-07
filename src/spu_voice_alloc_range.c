/* spu_voice_alloc_range 0x15b5f0: claims the first free SPU voice in first..last (marks it 3) and returns it; -1 none free, -2 first above 48, -3 bad range. */
#include "sound.h"

int spu_voice_alloc_range(unsigned int first, unsigned int last)
{
    if (first > 48)
        return -2;
    if (last < first || last > 48)
        return -3;
    do {
        if (sndcmd_voice_state[first] == 0) {
            sndcmd_voice_state[first] = 3;
            return first;
        }
        first++;
    } while (first <= last);
    return -1;
}
