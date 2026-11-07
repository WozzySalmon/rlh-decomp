/* spawn_mode1 0x1036f8: spawner mode 1: reaps the slots whose creature is
 * gone; with a delay, once every emptied template slot is empty (all
 * defined slots were reaped) it starts the countdown; when there is no
 * delay or the countdown is 0, refills each empty slot with a template.
 * Returns the last copy made (0 if none). */
#include "scriptent.h"

Actor *spawn_mode1(Actor *spawner)
{
    SpawnerData *d = SPAWNER(spawner);
    SpawnSlot *slots = d->slots;
    Actor *spawned = 0;
    float delay;
    int reaped = 0, i;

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
            for (i = 0; i < 4; i++) {
                if (d->template_decl[i] != -1 && slots[i].actor == 0)
                    empty++;
            }
            if (reaped == empty)
                d->countdown = delay;
        }
        if (delay != 0.0f && d->countdown != 0.0f)
            return spawned;
    }
    for (i = 0; i < 4; i++) {
        if (d->template_decl[i] == -1)
            continue;
        if (slots[i].actor && !spawn_copy_dead(&slots[i], d->keep_corpses == 0))
            continue;
        if (spawn_allowed(spawner)) {
            spawned = spawn_copy(spawner, i);
            slots[i].actor = spawned;
            if (spawned)
                slots[i].serial = ACTOR_SERIAL(spawned);
            else
                slots[i].serial = 0;
        }
    }
    return spawned;
}
