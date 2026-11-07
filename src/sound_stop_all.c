/* sound_stop_all 0x15f090: stops all sound: freezes the voices' pitches, then for each voice in use by state: 1 released at once, 2 and 3 released unless stream-backed (then flagged to stop, 0x20), 4 flagged to stop, 6 flagged to stop and resume (0x100), 5 and any other state leave the loop spinning on it (the original does; no replay reaches it). With `wait`, pumps sound_update and sound_sync up to sound_stop_wait_frames times while voices remain; clears the paused flag, restores the pitches. -4 if sound is off. */
#include "sound.h"
#include "screen.h"

int sound_stop_all(int wait)
{
    SoundVoice *v;
    SoundVoice *next;

    if (!(sound_system.flags & 1))
        return -4;
    sndcmd_freeze_all_voices();
    v = sound_voice_list;
    while (v) {
        switch (v->state) {
        case 1:
            next = v->next;
            soft_voice_release(v);
            v = next;
            break;
        case 2:
        case 3:
            if ((v->bits_84 >> 27) & 1) {
                v->flags |= 0x20;
                v = v->next;
            } else {
                next = v->next;
                soft_voice_release(v);
                v = next;
            }
            break;
        case 4:
            v->flags |= 0x20;
            v = v->next;
            break;
        case 6:
            v->flags |= 0x100;
            v->flags |= 0x20;
            v = v->next;
            break;
        default:
            break;
        }
    }
    if (wait && sound_stop_wait_frames != 0 && sound_system.soft_voices_active != 0) {
        int n = sound_stop_wait_frames;

        do {
            n--;
            sound_update();
            sound_sync();
            if (n == 0)
                break;
        } while (sound_system.soft_voices_active != 0);
    }
    sound_system.flags &= ~2;
    sndcmd_restore_all_voice_pitches();
    return 0;
}
