/* spawn_mode3 0x1034f0: spawner mode 3, one creature at a time in turn.
 * Each slot holding a real actor (signed pointer above 0) whose creature
 * is gone (spawn_copy_dead, corpses counted) is emptied; the next slot
 * after it, going round, that has a template is marked -1 (due to fill)
 * and the spawner notes a reap. With a delay: a reap while the countdown
 * is 0 starts the countdown and returns 0; a running countdown returns 0.
 * Otherwise the first marked slot with a template is filled with a copy
 * if spawning is allowed (the slot goes back to -1 if the copy fails).
 * Returns the copy made, else 0 (verified; the same slot array is read
 * each pass). */
#include "scriptent.h"

Actor *spawn_mode3(Actor *spawner)
{
    SpawnerData *d = SPAWNER(spawner);
    Actor *spawned = 0;
    float delay;
    int reaped = 0, i, k, j;

    for (i = 0; i < 4; i++) {
        SpawnSlot *slots = d->slots;

        if ((int)slots[i].actor > 0 && spawn_copy_dead(&slots[i], 1)) {
            slots[i].actor = 0;
            for (k = 1; k < 4; k++) {
                j = (i + k) % 4;
                if (d->template_decl[j] != -1) {
                    slots[j].actor = (Actor *)-1;
                    break;
                }
            }
            reaped = 1;
        }
    }
    delay = d->delay;
    if (delay != 0.0f) {
        if (d->countdown == 0.0f) {
            if (reaped) {
                d->countdown = delay;
                return 0;
            }
        } else {
            return spawned;
        }
    }
    for (j = 0; j < 4; j++) {
        SpawnSlot *slots = d->slots;

        if (d->template_decl[j] == -1 || slots[j].actor != (Actor *)-1)
            continue;
        if (!spawn_allowed(spawner))
            continue;
        spawned = spawn_copy(spawner, j);
        slots[j].actor = spawned;
        if (spawned)
            slots[j].serial = ACTOR_SERIAL(spawned);
        else
            slots[j].actor = (Actor *)-1;
        return spawned;
    }
    return spawned;
}
