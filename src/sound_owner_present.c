/* sound_owner_present 0x1adb90: whether a sound owner pointer is non-null. */
#include "sound.h"

int sound_owner_present(void *owner)
{
    return owner != 0;
}
