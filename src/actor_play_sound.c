/* actor_play_sound 0x195028: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the file's own
 * globals are OWN (actor_next_serial, sound_track_count), the track taken as &sound_tracks[sound_track_count++],
 * flags updated as one 64-bit word, and the position copied through a pointer pv = &t->pos).
 * Queues a sound for an actor: the first sound
 * record with the key and a track takes the next free sound track (50 at
 * most); returns the track's serial, 0 when nothing was queued. */
#include "rlh.h"
OWN(0x410108, int actor_next_serial);
OWN(0x410114, int sound_track_count);
#include "gameplay.h"
#include "sound.h"

int actor_play_sound(int sound, Actor *actor, int a2, float f12, float f13, int a3)
{
    int i;
    SoundRecord *r;
    SoundTrack *t;
    RwV3d *pv;
    RwV3d *position = (RwV3d *)a2;   /* optional source position (verified) */

    if (sound == 0 || sound_track_count >= 50)
        return 0;
    r = sound_records;
    for (i = 0; i < sound_record_count; i++, r = (SoundRecord *)((char *)r + 0x3c)) {
        if (r->id != sound || r->track == 0)
            continue;
        t = &sound_tracks[sound_track_count++];
        pv = &t->pos;
        t->volume = f13;
        t->owner = actor;
        *(long *)&t->flags = (*(long *)&t->flags & ~1L) | (a3 & 1);
        t->record = r;
        if (position) {
            pv->x = position->x;
            pv->y = position->y;
            pv->z = position->z;
        }
        t->volume_change = f12;
        t->frame = 0;
        t->slot = sound_descriptor_priority(r->track);
        t->sound = actor_next_serial++;
        sound_duck_apply((unsigned short)t->slot);
        return t->sound;
    }
    return 0;
}
