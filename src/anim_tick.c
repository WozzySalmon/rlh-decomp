/* anim_tick 0x195230: UNCHECKED (match_check.py: NO MATCH, 139 words differ, ours 165 words, original 164; without
 * the pins the last-track pointer and the frame halfword take other registers, and the saved registers shift by
 * one (s3 for the original's s2); the volatile cast on the frame read went too; 2026-11-20: was a forced match,
 * its 15 register pins, six empty asms and a volatile cast dropped by the owner's rule of 2026-11-19).
 * The forced match's notes:
 * the wrap arm reloads the bound, the two mirrored index/counter locals pin the original's registers, both removal
 * copies use the actor_sound_stop shape, and the loop-frame local is masked after the record load.
 * One update of the playing sound tracks: each steps a frame and plays that frame's events. A track past its last
 * frame loops (to its loop frame) while its channel group has sounds,
 * else it is removed: the last entry moves into its place and is ticked
 * next (verified). Then the voice-over and the finished sounds. */
#include "rlh.h"
OWN(0x410114, int sound_track_count);
#include "sound.h"

#define VOLUME_EVENT 613   /* clip_event_sound's id argument (meaning open) */

/* pv points at SoundTrack.pos, 16 bytes into a track; get the track back from it. */
#define TRACK(pv) ((SoundTrack *)((char *)(pv) - 16))

static __inline__ int remove1(SoundTrack *dst, RwV3d *pv, SoundTrack *base, SoundTrack *slot_track, int mask)
{
    SoundTrack *last;
    RwV3d *lp;
    int c;
    unsigned short fr;
    int snd;
    long f;

    sound_duck_release(slot_track->slot);
    c = sound_track_count;
    c--;
    sound_track_count = c;
    last = (SoundTrack *)((c << 6) + (int)base);
    lp = &last->pos;
    TRACK(pv)->pos.x = lp->x;
    TRACK(pv)->pos.y = lp->y;
    TRACK(pv)->pos.z = lp->z;
    TRACK(pv)->slot = last->slot;
    fr = last->frame;
    dst[1].record = last->record;
    dst[1].owner = last->owner;
    snd = last->sound;
    TRACK(pv)->sound = snd;
    TRACK(pv)->frame = fr;
    TRACK(pv)->volume_change = last->volume_change;
    TRACK(pv)->volume = last->volume;
    f = *(long *)&TRACK(pv)->flags;
    f = (f & mask) | (last->flags & 1);
    *(long *)&TRACK(pv)->flags = f;
    return c;
}

static __inline__ int remove2(SoundTrack *t, RwV3d *pv, SoundTrack *base, int mask)
{
    SoundTrack *last;
    RwV3d *pp;
    SoundRecord *rec;
    void *own;
    int m;
    long fl;
    int c;
    int frame;

    sound_duck_release(t->slot);
    c = sound_track_count;
    c--;
    sound_track_count = c;
    last = (SoundTrack *)((c << 6) + (int)base);
    pp = &last->pos;
    TRACK(pv)->pos.x = pp[0].x;
    TRACK(pv)->slot = last->slot;
    TRACK(pv)->pos.y = pp[0].y;
    frame = *(unsigned short *)&last->frame;
    TRACK(pv)->pos.z = pp[0].z;
    rec = last->record;
    fl = *(long *)&TRACK(pv)->flags;
    fl = fl & mask;
    own = last->owner;
    m = last->sound;
    TRACK(pv)->volume_change = last->volume_change;
    TRACK(pv)->record = rec;
    TRACK(pv)->owner = own;
    TRACK(pv)->sound = m;
    TRACK(pv)->frame = frame;
    TRACK(pv)->volume = last->volume;
    fl |= last->flags & 1;
    *(long *)&TRACK(pv)->flags = fl;
    return c;
}

void anim_tick(void)
{
    SoundTrack *t;
    RwV3d *pv;
    int i;
    int j;
    SoundTrack *base;
    int mask;
    int n;
    int entry;
    int more;
    i = 0;
    j = 0;
    t = sound_tracks;
    entry = sound_track_count;
    if (entry <= 0) goto done;
    mask = ~1;
    base = sound_tracks;
    pv = &sound_tracks[1].pos;
    n = entry;

    do {
        SoundRecord *r;
        unsigned int frame;
        unsigned int last;
        unsigned int f;
        r = t->record;
        f = t->frame + 1;
        t->frame = f;
        last = r->last_frame;
        frame = f & 0xffff;

        if (last < frame) {
            t->frame = r->loop_frame;
            frame = t->frame;
            if (!(frame < last)) {
                if (sound_slot_count(t->slot) == 0) {
                    i--;
                    j--;
                    pv = (RwV3d *)((char *)pv - 64);
                    n = remove1(&base[j], pv, base, t, mask);
                    goto bottom;
                } else {
                    t++;
                    n = sound_track_count;
                }
                goto bottom;
            }
        }
        if (t->frame != 0) {
            sound_track_frame(t->owner, &t->pos, t->sound, r->track, frame, t->flags & 1, t->volume);
            if (0.0f < t->volume_change) {
                clip_event_sound(t->sound, VOLUME_EVENT, t->volume_change);
                t->volume_change = 0.0f;
            }
            t++;
            n = sound_track_count;
            goto bottom;
        } else if (r->last_frame == 1 && sound_actor_playing(t->sound)) {
            n = sound_track_count;
            t->frame++;
            t++;
        } else {
            j--;
            i--;
            pv = (RwV3d *)((char *)pv - 64);
            n = remove2(t, pv, base, mask);
        }
    bottom:
        pv = (RwV3d *)((char *)pv + 64);
        i++;
        j++;
        more = i < n;
    } while (more);
done:
    voice_over_tick();
    sound_reap_finished();
}
