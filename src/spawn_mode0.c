/* spawn_mode0 0x103ad8: Spawner mode 0: when it has no delay or its countdown is 0, spawns a copy into every slot with
 * a template, then starts the countdown (the delay). Returns the last copy (0 if none). */
#include "scriptent.h"

Actor *spawn_mode0(Actor *spawner)
{
    SpawnerData *d = SPAWNER(spawner);
    Actor *spawned = 0;
    int i;
    int *templates;

    templates = d->template_decl;   /* nudge: the array's address kept in a variable, as the original does */
    if (d->delay != 0.0f && d->countdown != 0.0f)
        return 0;
    for (i = 0; i < 4; i++) {
        if (templates[i] != -1)
            spawned = spawn_copy(spawner, i);
    }
    d->countdown = d->delay;
    return spawned;
}
