/* sound_lip_data 0x155d98: The lip-sync data of a voice handle; a null handle returns whatever v0 held (verified: the
 * original just returns), and the tail jump leaves the callee's v0 as the return value.
 * Written this way to match: the call is written without `return` so the compiler tail-jumps as the original did. */
#include "sound.h"

int sound_lip_data(int handle)
{
    if (handle)
        sound_handle_lip_data(handle);
}
