/* actor_sound_stop 0x195138: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the guard
 * precedes i/base/mask/n/pv, the loop tail reloads the count into v1 with an empty asm, and the flags mask is a
 * constant so the and lands after the last stores).
 * Stops the sounds a track serial owns, fading
 * over `fade` seconds, and drops the track: the last track moves into its
 * place (no duck release, unlike anim_tick's removal). */
#include "rlh.h"
OWN(0x410114, int sound_track_count);
#include "gameplay.h"
#include "sound.h"

void actor_sound_stop(int handle, float fade)
{
    register int i asm("$4");
    register int count asm("$6");
    register int bound asm("$3");
    register int n asm("$10");
    register int off asm("$3");
    register int m asm("$8");
    SoundTrack *t;
    register SoundTrack *base asm("$7");
    register SoundTrack *last asm("$3");
    register RwV3d *pp asm("$4");
    register RwV3d *pv asm("$9");
    register SoundRecord *rec asm("$6");
    register void *own asm("$7");
    register long fl asm("$5");
    int frame;

    if (handle == 0)
        return;
    sound_stop_matching(handle, 0x265, fade);
    count = sound_track_count;
    t = sound_tracks;
    bound = count;
    /* nudge: the tied asm emits no instruction; it keeps the count copy in v1. */
    asm volatile("" : "=r"(bound) : "0"(bound));
    i = 0;
    if (bound <= 0)
        return;
    base = t;
    /* nudge: the tied asm emits no instruction; it builds the base from a1. */
    asm volatile("" : "=r"(base) : "0"(base));
    m = -2;  /* nudge: keeps the -2 in t0 for the flags mask */
    n = bound;
    pv = &t->pos;
    do {
        if (t->sound != handle) continue;
        n = bound - 1;
        off = n << 6;
        last = (SoundTrack *)((int)off + (int)base); /* nudge: index first in the addu */
        pp = (RwV3d *)((char *)last + 16);
        pv->x = pp[0].x;
        *(unsigned short *)((char *)pv + 20) = last->slot;
        pv->y = pp[0].y;
        frame = *(volatile unsigned short *)((char *)last + 38);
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
        asm volatile("" ::: "memory"); /* nudge: keep the flags store last */
        fl |= last->flags & 1;
        *(long *)((char *)pv + 32) = fl;
        break;
    } while (i++, ({ asm volatile("" : "=r"(bound) : "0"(count)); }), t++,
                pv = (RwV3d *)((char *)pv + 64), i < bound);
    sound_track_count = n;
}
