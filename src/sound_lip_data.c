/* sound_lip_data 0x155d98: the lip-sync data of a voice handle; a null handle
 * returns whatever v0 held (verified: the original just returns). */
#include "sound.h"

int sound_lip_data(int handle)
{
    if (handle)
        return sound_handle_lip_data(handle);
}
