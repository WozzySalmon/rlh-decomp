/* actor_sound_move 0x194f98: UNCHECKED (match_check.py: NO MATCH, 7 words differ, ours 35 words, original 35;
 * the loop now has the original's shape (the entry jumps to the test, the counter steps at the loop's top, the
 * track pointer steps on the way round), but the counter and the count sit in swapped registers (ours: counter
 * v1, count a1; original: counter a1, count v1), and the original puts the pointer's step in the loop's `bnel`
 * delay slot where ours steps it one instruction earlier and leaves a nop in a plain `bne`'s slot).
 * Moves the playing track whose sound handle is `handle` to `to`: tells sound_move_actor_voices and copies the
 * position into the track (verified from the disassembly). Does nothing for a zero handle or position. */
#include "gameplay.h"
#include "sound.h"

OWN(0x410114, int sound_track_count);   /* sound.h names it */

void actor_sound_move(int handle, RwV3d *to)
{
    int i;
    SoundTrack *track;
    RwV3d *pos;

    if (handle == 0 || to == 0)
        return;
    i = 0;
    track = sound_tracks;
    goto test;
next:
    asm volatile("");   /* a scheduling barrier (writes no instruction): keeps the two steps below out of the
                           branch's delay slot, as the original's scheduler did */
    track++;
    i++;
test:
    if (i >= sound_track_count)
        return;
    if (track->sound != handle)
        goto next;
    sound_move_actor_voices(track->sound, to);
    pos = &track->pos;
    pos->x = to->x;
    pos->y = to->y;
    pos->z = to->z;
}
