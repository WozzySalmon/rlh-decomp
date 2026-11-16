/* spawn_mode3 0x1034f0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the rotation index
 * written inline as decl[(i + k) % 4] in both places, so the compiler's own temporary is tied in place (the modulo
 * chain in a0/v0) where a named variable got its own register; spawn_copy's result through a copy local (as
 * spawn_mode1), the actor test as an int compare so loop2's two -1 tests share one constant and the store's
 * pointer -1 another, the k loop a do-while with break, and the delay path one guarded refill loop: an early
 * `return spawned` there adds two words, as GCC returns a literal zero).
 * Spawner mode 3, one creature at a time in turn.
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
    SpawnSlot *slots = d->slots;
    int *decl = d->template_decl;
    Actor *spawned = 0, *copy;
    float delay;
    int reaped = 0, i, j, k;

    for (i = 0; i < 4; i++) {
        if ((int)slots[i].actor > 0 && spawn_copy_dead(&slots[i], 1)) {
            slots[i].actor = 0;
            k = 1;
            do {
                if (decl[(i + k) % 4] != -1) {
                    slots[(i + k) % 4].actor = (Actor *)-1;
                    break;
                }
                k++;
            } while (k < 4);
            reaped = 1;
        }
    }
    delay = d->delay;
    if (delay != 0.0f && d->countdown == 0.0f && reaped) {
        d->countdown = delay;
        return 0;
    }
    if (delay == 0.0f || d->countdown == 0.0f) {
        for (j = 0; j < 4; j++) {
            if (decl[j] == -1)
                continue;
            if ((int)slots[j].actor != -1)
                continue;
            if (!spawn_allowed(spawner))
                continue;
            copy = spawn_copy(spawner, j);
            slots[j].actor = copy;
            spawned = copy;
            if (spawned)
                slots[j].serial = ACTOR_SERIAL(spawned);
            else
                slots[j].actor = (Actor *)-1;
            break;
        }
    }
    return spawned;
}
