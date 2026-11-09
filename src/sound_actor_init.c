/* sound_actor_init 0x12b410: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Starts a sound actor (verified): clears its playing flag, timer and handles, sets its slot count to the number of
 * non-empty slots of its nine (the field is named repeat in SoundActorData; the stored count is what the port's notes
 * call the slots in use) and its last slot to -1. The count is written as an increment of the field, not a local
 * counter: GCC then reads the 0 it just stored and keeps the value in its own register across the loop. */
#include "gameplay.h"

void sound_actor_init(Actor *actor)
{
    SoundActorData *s = (SoundActorData *)((char *)actor + 0x168);
    int i;

    s->playing = 0;
    s->timer = 0.0f;
    s->handle = 0;
    s->handle2 = 0;
    s->repeat = 0;
    s->slot = -1;
    for (i = 0; i < 9; i++)
        if (s->slots[i] != 0)
            s->repeat++;
}
