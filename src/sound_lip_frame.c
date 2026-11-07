/* sound_lip_frame 0x155db0: the lip-sync frame of a voice handle; a null handle
 * returns whatever v0 held (verified: the original just returns). */
#include "sound.h"

int sound_lip_frame(int handle)
{
    if (handle)
        return sound_handle_lip_frame(handle);
}
