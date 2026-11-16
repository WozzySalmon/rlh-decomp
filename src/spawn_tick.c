/* spawn_tick 0x103b98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the switch arms assigning
 * one spawned local that the single return at the end reads, with the cases in the original's layout order 1, 3,
 * 2).
 * One spawner update. Stops when it has reached its
 * total (max_total > 0); counts its respawn countdown down by 1/30 s; then
 * runs the mode's routine (1, 3, 2 and default 0; mode 4 does nothing).
 * Returns the creature spawned, or 0. */
#include "scriptent.h"

Actor *spawn_tick(Actor *spawner)
{
    SpawnerData *d = SPAWNER(spawner);
    Actor *spawned = 0;

    if (d->max_total > 0 && !(d->total < d->max_total))
        return 0;
    if (d->delay != 0.0f && d->countdown > 0.0f) {
        d->countdown -= 1.0f / 30.0f;
        if (d->countdown < 0.0f)
            d->countdown = 0.0f;
    }
    switch (d->mode) {
    case 1:
        spawned = spawn_mode1(spawner);
        break;
    case 3:
        spawned = spawn_mode3(spawner);
        break;
    case 2:
        spawned = spawn_mode2(spawner);
        break;
    case 4:
        break;
    default:
        spawned = spawn_mode0(spawner);
        break;
    }
    return spawned;
}
