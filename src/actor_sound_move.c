/* actor_sound_move 0x194f98: UNCHECKED (match_check.py: NO MATCH, 30 words differ, ours 36 words, original 35; same behaviour, but the original's loop is not
 * inverted: it jumps to a top test (count loaded in the jump's delay slot) placed after the increment, ours tests at the bottom).
 * Moves the playing track whose sound handle is `handle` to `to`: tells sound_move_actor_voices and copies the
 * position into the track (verified from the disassembly). Does nothing for a zero handle or position. */
#include "gameplay.h"
#include "sound.h"

OWN(0x410114, int sound_track_count);   /* sound.h names it */

void actor_sound_move(int handle, RwV3d *to)
{
    int i;
    SoundTrack *track;
    RwV3d *pos;

    if (handle == 0 || to == 0)
        return;
    track = sound_tracks;
    for (i = 0; i < sound_track_count; i++) {
        if (track->sound == handle) {
            sound_move_actor_voices(track->sound, to);
            pos = &track->pos;
            pos->x = to->x;
            pos->y = to->y;
            pos->z = to->z;
            return;
        }
        track++;
    }
}
