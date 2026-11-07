/* sound_descriptor_priority 0x155fe8: the signed byte at +0x1c of a track descriptor
 * (its group), 0 when the descriptor's first halfword is 0 (verified). */
#include "sound.h"

int sound_descriptor_priority(void *track)
{
    if (*(unsigned short *)track == 0)
        return 0;
    return ((signed char *)track)[0x1c];
}
