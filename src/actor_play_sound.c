/* actor_play_sound 0x195028: queues a sound for an actor: the first sound
 * record with the key and a track takes the next free sound track (50 at
 * most); returns the track's serial, 0 when nothing was queued. */
#include "gameplay.h"
#include "sound.h"

int actor_play_sound(int sound, Actor *actor, int a2, int a3, float f12, float f13)
{
    int count = sound_track_count;
    int i;
    SoundRecord *r;
    SoundTrack *t;
    RwV3d *position = (RwV3d *)a2;   /* optional source position (verified) */

    if (sound == 0 || count >= 50)
        return 0;
    r = sound_records;
    for (i = 0; i < sound_record_count; i++, r = (SoundRecord *)((char *)r + 0x3c)) {
        if (r->id != sound || r->track == 0)
            continue;
        t = &sound_tracks[count];
        sound_track_count = count + 1;
        t->volume = f13;
        t->owner = actor;
        t->flags = (t->flags & ~1u) | (a3 & 1);
        t->record = r;
        if (position)
            t->pos = *position;
        t->volume_change = f12;
        t->frame = 0;
        t->slot = sound_descriptor_priority(r->track);
        t->sound = sound_serial++;
        sound_duck_apply((unsigned short)t->slot);
        return t->sound;
    }
    return 0;
}
