/* sound_pause_except_ambience 0x1564a8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Once (system flag 2), sets flag 0x80
 * (pause) on every voice in use except types 1 and 0x1e and state 6; when
 * `wait`, runs a vblank, a sound frame and three syncs so it takes effect
 * (verified). */
#include "sound.h"
#include "screen.h"

void sound_pause_except_ambience(int wait)
{
    SoundVoice *v;

    if (sound_system.flags & 2)
        return;
    for (v = sound_voice_list; v; v = v->next) {
        int type = (signed char)(v->bits_84 >> 16);   /* byte +0x86 (little endian) */

        if (type == 1 || type == 30 || v->state == 6)
            continue;
        v->flags |= 0x80;
    }
    if (wait) {
        wait_vblank();
        sound_frame_update();
        sound_sync();
        sound_sync();
        sound_sync();
    }
    sound_system.flags |= 2;
}
