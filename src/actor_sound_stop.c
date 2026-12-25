/* actor_sound_stop 0x195138: byte for byte the original's (match_check.py: MATCH, 2026-11-21).
 * Stops the sounds a track serial owns, fading
 * over `fade` seconds, and drops the track: the last track moves into its
 * place (no duck release, unlike anim_tick's removal). */
#include "rlh.h"
OWN(0x410114, int sound_track_count);
#include "gameplay.h"
#include "sound.h"

static __inline__ void v3assign(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void actor_sound_stop(int handle, float fade)
{
    int i;
    SoundTrack *track;

    if (handle == 0)
        return;
    sound_stop_matching(handle, 0x265, fade);
    track = sound_tracks;
    for (i = 0; i < sound_track_count; track++, i++) {
        if (track->sound == handle) {
            SoundTrack *last = &sound_tracks[--sound_track_count];
            SoundTrack *dst = &sound_tracks[i];

            v3assign(&dst->pos, &last->pos);
            dst->record = last->record;
            dst->owner = last->owner;
            dst->sound = last->sound;
            dst->slot = last->slot;
            dst->frame = last->frame;
            dst->volume_change = last->volume_change;
            dst->volume = last->volume;
            /* nudge: the flags word's bit-field view (sound.h) gives the original's bit-0 copy */
            ((SoundTrackFlagBit *)&dst->flags)->occludes = ((SoundTrackFlagBit *)&last->flags)->occludes;
            break;
        }
    }
}
