/* sound_pause_all 0x15eef8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Once (system flag 2), sets the pause flag (0x80) on every voice in use except state 6; when `wait`, runs a
 * vblank, a sound frame and four syncs so it takes effect. -4 if sound is off, -5 if already paused. */
#include "sound.h"
#include "screen.h"

int sound_pause_all(int wait)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1))
        return -4;
    if ((sound_system.flags >> 1) & 1)
        return -5;
    for (v = sound_voice_list; v; v = v->next) {
        if (v->state != 6)
            v->flags |= 0x80;
    }
    if (wait) {
        wait_vblank();
        sound_frame_update();
        sound_wait_for_sync_flag();
        sound_sync();
        sound_sync();
        sound_sync();
    }
    sound_system.flags |= 2;
    return 0;
}
