/* sound_resume_all 0x15efc0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the flags clear read
 * as signed, `(int)sound_system.flags & ~2`, so the mask is one addiu -3 rather than lui/ori, which also put the
 * flags load in the if's delay slot).
 * After a pause, flags the state-6 voices to resume (0x100); when `wait`, runs a vblank, a sound frame and four
 * syncs; clears the paused flag (2). -4 if sound is off, -5 if not paused. */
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
    /* read as signed so the clear is the original's one addiu -3 mask; the same value */
    sound_system.flags = (int)sound_system.flags & ~2;
    return 0;
}
