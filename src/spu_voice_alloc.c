/* spu_voice_alloc 0x15c418: claims a free SPU voice from 0 to 47. */
#include "sound.h"

int spu_voice_alloc(void)
{
    return spu_voice_alloc_range(0, 47);
}
