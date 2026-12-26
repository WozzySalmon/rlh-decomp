/* sound_frame_update 0x15f1c8: The per-frame sound update and the IOP sync step; -4 if sound is off. */
#include "sound.h"

int sound_frame_update(void)
{
    if (!(sound_system.flags & 1))
        return -4;
    sound_update();
    sound_iop_sync_step();
    return 0;
}
