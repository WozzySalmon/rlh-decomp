/* spu_voice_alloc_range 0x15b5f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a while loop,
 * not do-while, reuses the earlier last<first test as the entry guard and keeps the base recomputed in the
 * loop-back delay slot).
 * Claims the first free SPU voice in first..last (marks it 3) and returns it; -1 none free, -2 first above 48, -3
 * bad range. */
#include "sound.h"

int spu_voice_alloc_range(unsigned int first, unsigned int last)
{
    if (first > 48)
        return -2;
    if (last < first || last > 48)
        return -3;
    while (first <= last) {
        if (sndcmd_voice_state[first] == 0) {
            sndcmd_voice_state[first] = 3;
            return first;
        }
        first++;
    }
    return -1;
}
