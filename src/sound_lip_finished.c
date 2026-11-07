/* sound_lip_finished 0x155dc8: 1 when the handle exists and its state is 6, else 0 (verified). */
#include "sound.h"

int sound_lip_finished(int handle)
{
    if (handle == 0)
        return 0;
    return sound_handle_state(handle) == 6;
}
