/* sound_resume_all 0x15efc0: after a pause, flags the state-6 voices to resume (0x100); when `wait`, runs a vblank, a sound frame and four syncs; clears the paused flag (2). -4 if sound is off, -5 if not paused. */
#include "sound.h"
#include "screen.h"

int sound_resume_all(int wait)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    if (!((sound_system.flags >> 1) & 1))
        return -5;
    for (v = sound_voice_list; v; v = v->next) {
        if (v->state == 6)
            v->flags |= 0x100;
    }
    if (wait) {
        wait_vblank();
        sound_frame_update();
        sound_wait_for_sync_flag();
        sound_sync();
        sound_sync();
        sound_sync();
    }
    sound_system.flags &= ~2;
    return 0;
}
