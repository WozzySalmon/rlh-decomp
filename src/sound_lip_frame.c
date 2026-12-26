/* sound_lip_frame 0x155db0: The lip-sync frame of a voice handle; a null handle returns whatever v0 held (verified:
 * the original just returns), and the tail jump leaves the callee's v0 as the return value. The call is written
 * without `return`, as in sound_lip_data: this compiler tail-jumps only a call whose value is unused.
 * Written this way to match: the call written without `return`, as in sound_lip_data. */
#include "sound.h"

int sound_lip_frame(int handle)
{
    if (handle)
        sound_handle_lip_frame(handle);
}
