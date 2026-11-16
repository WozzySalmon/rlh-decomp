/* sound_owner_present 0x1adb90: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Whether a sound owner pointer is non-null. */
#include "sound.h"

int sound_owner_present(void *owner)
{
    return owner != 0;
}
