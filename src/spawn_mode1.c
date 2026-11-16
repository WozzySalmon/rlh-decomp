/* spawn_mode1 0x1036f8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the early exit is a
 * goto to one shared 'return spawned' (a direct 'return spawned' there let GCC fold it to v0=0), spawn_copy's
 * result goes through a copy local, template_decl is a named int* base and each loop has its own counter).
 * Spawner mode 1: reaps the slots whose creature is
 * gone; with a delay, once every emptied template slot is empty (all
 * defined slots were reaped) it starts the countdown; when there is no
 * delay or the countdown is 0, refills each empty slot with a template.
 * Returns the last copy made (0 if none). */
#include "scriptent.h"

Actor *spawn_mode1(Actor *spawner)
{
    SpawnerData *d = SPAWNER(spawner);
    SpawnSlot *slots = d->slots;
    int *decl = d->template_decl;
    Actor *spawned = 0;
    float delay;
    int reaped = 0, i, j, k;

    for (i = 0; i < 4; i++) {
        if (slots[i].actor && spawn_copy_dead(&slots[i], d->keep_corpses == 0)) {
            slots[i].actor = 0;
            reaped++;
        }
    }
    delay = d->delay;
    if (delay != 0.0f) {
        if (d->countdown == 0.0f && reaped != 0) {
            int empty = 0;
            for (j = 0; j < 4; j++) {
                if (decl[j] != -1 && slots[j].actor == 0)
                    empty++;
            }
            if (reaped == empty)
                d->countdown = delay;
        }
        if (delay != 0.0f && d->countdown != 0.0f)
            goto out;
    }
    for (k = 0; k < 4; k++) {
        if (decl[k] == -1)
            continue;
        if (slots[k].actor && !spawn_copy_dead(&slots[k], d->keep_corpses == 0))
            continue;
        if (spawn_allowed(spawner)) {
            Actor *copy = spawn_copy(spawner, k);
            slots[k].actor = copy;
            spawned = copy;
            if (spawned)
                slots[k].serial = ACTOR_SERIAL(spawned);
            else
                slots[k].serial = 0;
        }
    }
out:
    return spawned;
}
