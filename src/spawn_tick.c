/* spawn_tick 0x103b98: one spawner update. Stops when it has reached its
 * total (max_total > 0); counts its respawn countdown down by 1/30 s; then
 * runs the mode's routine (1, 2, 3 and default 0; mode 4 does nothing).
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
    case 2:
        return spawn_mode2(spawner);
    case 1:
        return spawn_mode1(spawner);
    case 3:
        return spawn_mode3(spawner);
    case 4:
        return spawned;
    default:
        return spawn_mode0(spawner);
    }
}
