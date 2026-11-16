/* sound_stop_all 0x15f090: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the switch's
 * cases are in the original's block order (2/3 test, shared release, 6 falling into 4's stop block), the stream
 * bit is read from the 64-bit pair at +0x80, and the wait loop's guard assigns n in the condition).
 * Stops all sound: freezes the voices' pitches, then for each voice in use by state: 1 released at once, 2 and 3
 * released unless stream-backed (then flagged to stop, 0x20), 4 flagged to stop, 6 flagged to stop and resume
 * (0x100), 5 and any other state leave the loop spinning on it (the original does; no replay reaches it). With
 * `wait`, pumps sound_update and sound_sync up to sound_stop_wait_frames times while voices remain; clears the
 * paused flag, restores the pitches. -4 if sound is off. */
#include "sound.h"
#include "screen.h"

int sound_stop_all(int wait)
{
    SoundVoice *v;
    SoundVoice *next;
    int n;

    if (!(sound_system.flags & 1))
        return -4;
    sndcmd_freeze_all_voices();
    v = sound_voice_list;
    while (v) {
        switch (v->state) {
        case 2:
        case 3:
            /* the original tests the stream bit out of the 64-bit pair at +0x80 (bits_84 bit 27) */
            if ((int)(*(unsigned long long *)&v->bits_80 >> 59) & 1)
                goto stop;
            goto release;
        case 1:
        release:
            next = v->next;
            soft_voice_release(v);
            v = next;
            break;
        case 6:
            v->flags |= 0x100;
        case 4:
        stop:
            v->flags |= 0x20;
            v = v->next;
            break;
        }
    }
    if (wait && (n = sound_stop_wait_frames) != 0 && sound_system.soft_voices_active != 0) {
        do {
            n--;
            sound_update();
            sound_sync();
        } while (n != 0 && sound_system.soft_voices_active != 0);
    }
    /* the original clears the paused bit through an int view: `and` with addiu -3 */
    *(int *)&sound_system.flags &= -3;
    sndcmd_restore_all_voice_pitches();
    return 0;
}
