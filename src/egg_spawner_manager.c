/* egg_spawner_manager 0x12e0f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Runs while egg spawning is on (manager state running; verified: disassembly, roles inferred). For each launch
 * slot whose egg is gone or dead (health not above 0) it picks an unused spawner (egg_spawner_pick), marks it used
 * and launches an egg from it into the slot (egg_spawner_launch); the spawner then plays its clip (data +0x18) and
 * goes to state 2, or straight to state 3 when the level has no such clip. When no spawner is left the slot is
 * cleared and counted; once every slot is, the state becomes finished. */
#include "egg.h"
#include "gameplay.h"

OWN(0x40f6d4, int egg_launch_count);    /* launch slots in use this run */
OWN(0x40f6d8, int egg_manager_state);   /* EGG_MANAGER_* */

void egg_spawner_manager(void)
{
    int finished = 0;
    int i;
    int pick;
    Actor *spawner;
    int *d;

    if (egg_manager_state != EGG_MANAGER_RUNNING)
        return;
    for (i = 0; i < egg_launch_count; i++) {
        if (egg_launch_table[i] != 0 && ACTOR_HEALTH(egg_launch_table[i]) > 0)
            continue;
        pick = egg_spawner_pick();
        if (pick == -1) {
            egg_launch_table[i] = 0;
            finished++;
            continue;
        }
        spawner = egg_spawner_table[pick].spawner;
        egg_spawner_table[pick].used = 1;
        egg_spawner_launch(spawner, i);
        d = (int *)((char *)spawner + 0x168);
        if (anim_clip_lookup(d[0x18 / 4], spawner->anim->group)) {
            actor_start_clip(spawner, d[0x18 / 4], 18);
            ACTOR_STATE(spawner) = 2;
        } else {
            ACTOR_STATE(spawner) = 3;
        }
    }
    if (finished == egg_launch_count)
        egg_manager_state = EGG_MANAGER_DONE;
}
