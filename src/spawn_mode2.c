/* spawn_mode2 0x1038d0: spawner mode 2: respawns the whole group. Reaps
 * gone creatures; does nothing while any template slot still has a
 * creature; otherwise, with a delay it starts the countdown when something
 * was reaped, and when there is no delay or the countdown is 0 it refills
 * every template slot. Returns the last copy made (0 if none). */
#include "scriptent.h"

Actor *spawn_mode2(Actor *spawner)
{
    SpawnerData *d = SPAWNER(spawner);
    SpawnSlot *slots = d->slots;
    Actor *spawned = 0;
    float delay;
    int reaped = 0, defined = 0, empty = 0, i;

    for (i = 0; i < 4; i++) {
        if (slots[i].actor && spawn_copy_dead(&slots[i], d->keep_corpses == 0)) {
            slots[i].actor = 0;
            reaped = 1;
        }
        if (d->template_decl[i] != -1) {
            defined++;
            if (slots[i].actor == 0)
                empty++;
        }
    }
    if (empty != defined)
        return 0;
    delay = d->delay;
    if (delay != 0.0f && d->countdown == 0.0f && reaped)
        d->countdown = delay;   /* the original first re-checks that every template slot is empty: always true here */
    if (delay != 0.0f && d->countdown != 0.0f)
        return spawned;
    for (i = 0; i < 4; i++) {
        if (d->template_decl[i] == -1)
            continue;
        if (slots[i].actor && !spawn_copy_dead(&slots[i], d->keep_corpses == 0))
            continue;
        if (spawn_allowed(spawner)) {
            spawned = spawn_copy(spawner, i);
            slots[i].actor = spawned;
            slots[i].serial = ACTOR_SERIAL(spawned);   /* no null check, as the original */
        }
    }
    return spawned;
}
