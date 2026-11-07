/* actor_sound_stop 0x195138: stops the sounds a track serial owns, fading
 * over `fade` seconds, and drops the track: the last track moves into its
 * place (no duck release, unlike anim_tick's removal). */
#include "gameplay.h"
#include "sound.h"

void actor_sound_stop(int handle, float fade)
{
    int i, count;
    SoundTrack *t, *last;

    if (handle == 0)
        return;
    sound_stop_matching(handle, 0x265, fade);
    count = sound_track_count;
    t = sound_tracks;
    for (i = 0; i < count; i++, t++) {
        if (t->sound != handle)
            continue;
        last = &sound_tracks[count - 1];
        t->pos = last->pos;
        t->slot = last->slot;
        t->record = last->record;
        t->owner = last->owner;
        t->sound = last->sound;
        t->volume_change = last->volume_change;
        t->volume = last->volume;
        t->frame = last->frame;
        t->flags = (t->flags & ~1u) | (last->flags & 1);
        sound_track_count = count - 1;
        return;
    }
}
