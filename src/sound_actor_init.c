/* sound_actor_init 0x12b410: UNCHECKED (match_check.py: NO MATCH, 19 words differ, ours 21 words, original 22; the loop that counts the used sound slots: the original keeps the running count in its own register and computes count+1 before the test; ours folds it into the loop counter).
 * Starts a sound actor (verified): clears its playing flag, timer and handles, sets its slot count to the number of
 * non-empty slots of its nine (the field is named repeat in SoundActorData; the stored count is what the port's notes
 * call the slots in use) and its last slot to -1. */
#include "gameplay.h"

void sound_actor_init(Actor *actor)
{
    SoundActorData *s = (SoundActorData *)((char *)actor + 0x168);
    int i, n = 0, next;

    s->playing = 0;
    s->timer = 0.0f;
    s->handle = 0;
    s->handle2 = 0;
    s->repeat = 0;
    s->slot = -1;
    for (i = 0; i < 9; i++) {
        if (s->slots[i] != 0) {
            next = n + 1;
            s->repeat = next;
            n = next;
        }
    }
}
