/* spawn_mode2 0x1038d0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since spawn_copy's result
 * goes through a local of its own, as in spawn_mode1).
 * Spawner mode 2: respawns the whole group. Reaps gone creatures; does nothing while any template slot still has a
 * creature; otherwise, with a delay it starts the countdown when something was reaped, and when there is no delay or
 * the countdown is 0 it refills every template slot. Returns the last copy made (0 if none). */
#include "scriptent.h"

Actor *spawn_mode2(Actor *spawner)
{
    SpawnerData *d = SPAWNER(spawner);
    SpawnSlot *slots = d->slots;
    int *decl = d->template_decl;
    Actor *spawned = 0;
    float delay;
    int reaped = 0, defined = 0, empty = 0, i, j, k;

    for (i = 0; i < 4; i++) {
        if (slots[i].actor && spawn_copy_dead(&slots[i], d->keep_corpses == 0)) {
            slots[i].actor = 0;
            reaped = 1;
        }
        if (decl[i] != -1) {
            defined++;
            if (slots[i].actor == 0)
                empty++;
        }
    }
    if (empty != defined)
        return 0;
    delay = d->delay;
    if (delay != 0.0f && d->countdown == 0.0f && reaped) {
        /* The original re-checks every template slot here before starting
         * the countdown. Every template slot is empty at this point (empty
         * counted them all), so the test never fires; it is written out
         * because the original's code has it. */
        for (j = 0; j < 4; j++) {
            if (decl[j] == -1)
                continue;
            if (slots[j].actor)
                return 0;
        }
        d->countdown = delay;
    }
    if (delay == 0.0f || d->countdown == 0.0f) {
        for (k = 0; k < 4; k++) {
            if (decl[k] == -1)
                continue;
            if (slots[k].actor && !spawn_copy_dead(&slots[k], d->keep_corpses == 0))
                continue;
            if (spawn_allowed(spawner)) {
                Actor *copy = spawn_copy(spawner, k);

                slots[k].actor = copy;
                spawned = copy;
                slots[k].serial = ACTOR_SERIAL(spawned);
            }
        }
    }
    return spawned;
}
