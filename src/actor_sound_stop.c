/* actor_sound_stop 0x195138: UNCHECKED (match_check.py: NO MATCH, 51 words differ, ours 61 words, original 62;
 * without the six pins the track walk's index, count, bound and offsets take other registers, and the -2 mask is
 * made later (one word shorter); 2026-11-20: was a forced match, its 13 register pins, four empty asms and a
 * volatile cast dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: the guard precedes i/base/mask/n/pv, the loop tail
 * reloads the count into v1 with an empty asm, and the flags mask is a constant so the and lands after the last
 * stores.
 * Stops the sounds a track serial owns, fading
 * over `fade` seconds, and drops the track: the last track moves into its
 * place (no duck release, unlike anim_tick's removal). */
#include "rlh.h"
OWN(0x410114, int sound_track_count);
#include "gameplay.h"
#include "sound.h"

void actor_sound_stop(int handle, float fade)
{
    int i;
    int count;
    int bound;
    int n;
    int off;
    int m;
    SoundTrack *t;
    SoundTrack *base;
    SoundTrack *last;
    RwV3d *pp;
    RwV3d *pv;
    SoundRecord *rec;
    void *own;
    long fl;
    int frame;

    if (handle == 0)
        return;
    sound_stop_matching(handle, 0x265, fade);
    count = sound_track_count;
    t = sound_tracks;
    bound = count;
    i = 0;
    if (bound <= 0)
        return;
    base = t;
    m = -2;
    n = bound;
    pv = &t->pos;
    do {
        if (t->sound != handle) continue;
        n = bound - 1;
        off = n << 6;
        last = (SoundTrack *)((int)off + (int)base);
        pp = (RwV3d *)((char *)last + 16);
        pv->x = pp[0].x;
        *(unsigned short *)((char *)pv + 20) = last->slot;
        pv->y = pp[0].y;
        frame = *(unsigned short *)((char *)last + 38);
        pv->z = pp[0].z;
        rec = last->record;
        fl = *(long *)((char *)pv + 32);
        fl = fl & -2L;
        own = last->owner;
        m = last->sound;
        *(float *)((char *)pv + 24) = *(float *)((char *)last + 40);
        *(SoundRecord **)((char *)pv - 16) = rec;
        *(void **)((char *)pv - 12) = own;
        *(int *)((char *)pv + 16) = m;
        *(unsigned short *)((char *)pv + 22) = frame;
        *(float *)((char *)pv + 28) = *(float *)((char *)last + 44);
        fl |= last->flags & 1;
        *(long *)((char *)pv + 32) = fl;
        break;
    } while (i++, ({ bound = count; }), t++,
                pv = (RwV3d *)((char *)pv + 64), i < bound);
    sound_track_count = n;
}
