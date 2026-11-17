/* anim_tick 0x195230: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the wrap arm reloads the bound, the two mirrored index/counter locals pin the original's registers, both removal copies use the actor_sound_stop shape, and the loop-frame local is masked after the record load).
 * One update of the playing sound tracks: each
 * steps a frame and plays that frame's events. A track past its last
 * frame loops (to its loop frame) while its channel group has sounds,
 * else it is removed: the last entry moves into its place and is ticked
 * next (verified). Then the voice-over and the finished sounds. */
#include "rlh.h"
OWN(0x410114, int sound_track_count);
#include "sound.h"

#define VOLUME_EVENT 613   /* clip_event_sound's id argument (meaning open) */

static __inline__ int remove1(SoundTrack *dst, RwV3d *pv, SoundTrack *base, SoundTrack *slot_track, int mask)
{
    register SoundTrack *last asm("$4"); /* nudge: original's last pointer in $a0 */
    RwV3d *lp;
    int c;
    register unsigned short fr asm("$2"); /* nudge: original's frame halfword in $v0 */
    register int snd asm("$7"); /* nudge: original's sound in $a3 */
    register long f asm("$3"); /* nudge: original's flags accumulator in $v1 */

    sound_duck_release(slot_track->slot);
    c = sound_track_count;
    c--;
    sound_track_count = c;
    last = (SoundTrack *)((c << 6) + (int)base);
    lp = &last->pos;
    pv->x = lp->x;
    pv->y = lp->y;
    pv->z = lp->z;
    *(unsigned short *)((char *)pv + 20) = last->slot;
    fr = last->frame;
    ((SoundTrack *)((char *)dst + 64))->record = last->record;
    ((SoundTrack *)((char *)dst + 64))->owner = last->owner;
    snd = last->sound;
    *(int *)((char *)pv + 16) = snd;
    *(unsigned short *)((char *)pv + 22) = fr;
    *(float *)((char *)pv + 24) = last->volume_change;
    *(float *)((char *)pv + 28) = last->volume;
    asm volatile("" ::: "memory"); /* nudge: keep the flags load after the field stores */
    f = *(long *)((char *)pv + 32);
    f = (f & mask) | (last->flags & 1);
    *(long *)((char *)pv + 32) = f;
    return c;
}

static __inline__ int remove2(SoundTrack *t, RwV3d *pv, SoundTrack *base, int mask)
{
    register SoundTrack *last asm("$3"); /* nudge: original's last pointer in $v1 */
    register RwV3d *pp asm("$4"); /* nudge: original's source position base in $a0 */
    register SoundRecord *rec asm("$6"); /* nudge: original's record in $a2 */
    register void *own asm("$7"); /* nudge: original's owner in $a3 */
    register int m asm("$8"); /* nudge: original's sound in $t0 */
    register long fl asm("$5"); /* nudge: original's flags accumulator in $a1 */
    int c;
    int frame;

    sound_duck_release(t->slot);
    c = sound_track_count;
    c--;
    sound_track_count = c;
    last = (SoundTrack *)((c << 6) + (int)base);
    pp = (RwV3d *)((char *)last + 16);
    pv->x = pp[0].x;
    *(unsigned short *)((char *)pv + 20) = last->slot;
    pv->y = pp[0].y;
    frame = *(volatile unsigned short *)((char *)last + 38);
    pv->z = pp[0].z;
    rec = last->record;
    fl = *(long *)((char *)pv + 32);
    fl = fl & mask;
    own = last->owner;
    m = last->sound;
    *(float *)((char *)pv + 24) = *(float *)((char *)last + 40);
    *(SoundRecord **)((char *)pv - 16) = rec;
    *(void **)((char *)pv - 12) = own;
    *(int *)((char *)pv + 16) = m;
    *(unsigned short *)((char *)pv + 22) = frame;
    *(float *)((char *)pv + 28) = *(float *)((char *)last + 44);
    asm volatile("" ::: "memory"); /* nudge: keep the flags store last */
    fl |= last->flags & 1;
    *(long *)((char *)pv + 32) = fl;
    asm volatile(""); /* nudge: keep the two inlined copies apart */
    return c;
}

void anim_tick(void)
{
    SoundTrack *t;
    RwV3d *pv;
    register int i asm("$18"); /* nudge: original's counter in $s2 */
    int j;
    SoundTrack *base;
    int mask;
    register int n asm("$9"); /* nudge: original's loop bound in $t1 */
    register int entry asm("$3"); /* nudge: original's entry count in $v1 */
    register int more asm("$2"); /* nudge: original's loop condition in $v0 */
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
        register unsigned int f asm("$2"); /* nudge: original's frame value in $v0 */
        r = t->record;
        f = t->frame + 1;
        t->frame = f;
        asm volatile("" ::: "memory"); /* nudge: keep the frame store above the next load */
        last = r->last_frame;
        frame = f & 0xffff;

        if (last < frame) {
            t->frame = r->loop_frame;
            frame = t->frame;
            asm volatile("" ::: "memory"); /* nudge: keep the loop-frame store before the wrap test */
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
            asm volatile("" : "=r"(n) : "0"(sound_track_count)); /* nudge: count reload after the sound test */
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
