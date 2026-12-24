/* spu_voice_alloc 0x15c418: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Claims a free SPU voice from 0 to 47. */
#include "sound.h"

int spu_voice_alloc(int wanted)
{
    return spu_voice_alloc_range(0, 47);
}
