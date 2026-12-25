/* anim_tick 0x195230: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * One update of the playing sound tracks: each steps a frame and plays that frame's events. A track past its last
 * frame loops (to its loop frame) while its channel group has sounds, else it is removed: the last entry moves
 * into its place and is ticked next (verified). Then the voice-over and the finished sounds. */
#include "rlh.h"
OWN(0x410114, int sound_track_count);
#include "sound.h"

#define VOLUME_EVENT 613   /* clip_event_sound's id argument (meaning open) */

static __inline__ void v3assign(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* nudge: the flags word's bit-field view (sound.h) gives the original's bit-0 copy, as in actor_sound_stop */
static __inline__ void track_copy(SoundTrack *dst, SoundTrack *last)
{
    v3assign(&dst->pos, &last->pos);
    dst->record = last->record;
    dst->owner = last->owner;
    dst->sound = last->sound;
    dst->slot = last->slot;
    dst->frame = last->frame;
    dst->volume_change = last->volume_change;
    dst->volume = last->volume;
    ((SoundTrackFlagBit *)&dst->flags)->occludes = ((SoundTrackFlagBit *)&last->flags)->occludes;
}

void anim_tick(void)
{
    int i = 0;
    SoundTrack *t = sound_tracks;

    if (i < sound_track_count) {
        /* nudge: mirrored index j gives GCC the second GIV (s3 = sound_tracks + j * 64)
         * used for record/owner in the first removal copy, preventing cross-jumping with
         * the second removal copy. */
        int j = 0;

        for (; i < sound_track_count; i++, j++) {
            SoundRecord *r = t->record;

            t->frame++;
            if (t->frame > r->last_frame) {
                t->frame = r->loop_frame;
                if (t->frame >= r->last_frame) {
                    if (sound_slot_count(t->slot) == 0) {
                        SoundTrack *last;
                        SoundTrack *dst;
                        SoundTrack *prev;

                        j--;
                        i--;
                        sound_duck_release(t->slot);
                        sound_track_count--;
                        last = &sound_tracks[sound_track_count];
                        dst = &sound_tracks[i + 1];
                        prev = &sound_tracks[j];
                        v3assign(&dst->pos, &last->pos);
                        prev[1].record = last->record;
                        prev[1].owner = last->owner;
                        dst->sound = last->sound;
                        dst->slot = last->slot;
                        dst->frame = last->frame;
                        dst->volume_change = last->volume_change;
                        dst->volume = last->volume;
                        ((SoundTrackFlagBit *)&dst->flags)->occludes = ((SoundTrackFlagBit *)&last->flags)->occludes;
                    } else {
                        t++;
                    }
                    continue;
                }
            }
            if (t->frame != 0) {
                sound_track_frame(t->owner, &t->pos, t->sound, r->track, t->frame, t->flags & 1, t->volume);
                if (t->volume_change > 0.0f) {
                    clip_event_sound(t->sound, VOLUME_EVENT, t->volume_change);
                    t->volume_change = 0.0f;
                }
                t++;
            } else if (t->record->last_frame == 1 && sound_actor_playing(t->sound)) {
                t->frame++;
                t++;
            } else {
                j--;
                i--;
                sound_duck_release(t->slot);
                sound_track_count--;
                track_copy(&sound_tracks[i + 1], &sound_tracks[sound_track_count]);
            }
        }
    }
    voice_over_tick();
    sound_reap_finished();
}
