/* actor_sound_move 0x194f98: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since it is a plain
 * for loop that steps the track pointer before the counter (track++, i++), with no goto and no asm).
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
    for (i = 0; i < sound_track_count; track++, i++) {
        if (track->sound == handle) {
            sound_move_actor_voices(track->sound, to);
            pos = &track->pos;
            pos->x = to->x;
            pos->y = to->y;
            pos->z = to->z;
            break;
        }
    }
}
