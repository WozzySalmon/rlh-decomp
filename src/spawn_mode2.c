/* spawn_mode2 0x1038d0: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 130 words, original 130; reading
 * the serial first gives the original's v0/v1 registers, but the stack reload still precedes the actor store).
 * The volatile view of spawned that was already here keeps that
 * reload; a plain-C version without it is 120 words off.
 * Spawner mode 2: respawns the whole group. Reaps
 * gone creatures; does nothing while any template slot still has a
 * creature; otherwise, with a delay it starts the countdown when something
 * was reaped, and when there is no delay or the countdown is 0 it refills
 * every template slot. Returns the last copy made (0 if none). */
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
    if (delay != 0.0f && d->countdown != 0.0f)
        return spawned;
    for (k = 0; k < 4; k++) {
        if (decl[k] == -1)
            continue;
        if (slots[k].actor && !spawn_copy_dead(&slots[k], d->keep_corpses == 0))
            continue;
        if (spawn_allowed(spawner)) {
            int serial;
            spawned = spawn_copy(spawner, k);
            serial = OFS(*(Actor *volatile *)&spawned, int, 0x28);
            slots[k].actor = spawned;
            slots[k].serial = serial;
        }
    }
    return spawned;
}
