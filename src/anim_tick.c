/* anim_tick 0x195230: one update of the playing sound tracks: each
 * steps a frame and plays that frame's events. A track past its last
 * frame loops (to its loop frame) while its channel group has sounds,
 * else it is removed: the last entry moves into its place and is ticked
 * next (verified). Then the voice-over and the finished sounds. */
#include "sound.h"

#define VOLUME_EVENT 613   /* clip_event_sound's id argument (meaning open) */

static void remove_track(SoundTrack *t)
{
    SoundTrack *last;

    sound_duck_release(t->slot);
    last = &sound_tracks[--sound_track_count];
    t->pos = last->pos;
    t->slot = last->slot;
    t->record = last->record;
    t->owner = last->owner;
    t->sound = last->sound;
    t->volume_change = last->volume_change;
    t->volume = last->volume;
    t->frame = last->frame;
    t->flags = (t->flags & ~1u) | (last->flags & 1);
}

void anim_tick(void)
{
    SoundTrack *t = sound_tracks;
    int i;

    for (i = 0; i < sound_track_count; i++) {
        SoundRecord *r = t->record;
        unsigned int frame = ++t->frame;

        if (r->last_frame < frame) {
            frame = t->frame = r->loop_frame;
            if (!(frame < r->last_frame)) {
                if (sound_slot_count(t->slot) == 0) {
                    remove_track(t);
                    i--;
                } else {
                    t++;
                }
                continue;
            }
        }
        if (frame == 0) {
            if (r->last_frame == 1 && sound_actor_playing(t->sound)) {
                t->frame++;
                t++;
            } else {
                remove_track(t);
                i--;
            }
            continue;
        }
        sound_track_frame(t->owner, &t->pos, t->sound, r->track, frame, t->flags & 1, t->volume);
        if (0.0f < t->volume_change) {
            clip_event_sound(t->sound, VOLUME_EVENT, t->volume_change);
            t->volume_change = 0.0f;
        }
        t++;
    }
    voice_over_tick();
    sound_reap_finished();
}
