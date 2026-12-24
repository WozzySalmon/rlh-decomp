/* spawner_update 0x12d798: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since
 * actor_spawn_from_record is called as returning a value; found by decomp-permuter).
 * Timed spawner (verified: disassembly): with a controlled actor it is started while that actor is within its reach
 * (when above 0) and stopped otherwise; started, it waits its cooldown, then spawns the declared actor from the
 * declaration record (0x130 bytes each) `count` times, reloading the cooldown from the interval, and deletes itself
 * when none are left. Not started, it starts when its trigger is set. */
#include "spawner.h"
#include "level_data.h"

void spawner_update(Actor *actor)
{
    TimedSpawnerData *d = TIMED_SPAWNER_DATA(actor);
    int wait;

    if (controlled_actor == 0)
        return;
    if (0.0f < d->reach) {
        if (actor_distance(actor, controlled_actor) <= d->reach)
            d->started = 1;
        else
            d->started = 0;
    }
    if (d->started) {
        if (d->cooldown) {
            d->cooldown--;
        } else if (d->count) {
            /* called as a function that returns something, as actor_spawn_level_declarations calls it: with
             * spawner.h's void prototype the count and the interval load into each other's registers
             * (decomp-permuter, 2026-11-10) */
            ((Actor *(*)(char *))actor_spawn_from_record)((char *)decl_table + d->decl * DECL_RECORD_SIZE);
            wait = d->interval;
            d->count--;
            d->cooldown = wait;
        } else {
            actor_delete(actor);
        }
    } else if (trigger_get(d->trigger)) {
        d->started = 1;
    }
}
