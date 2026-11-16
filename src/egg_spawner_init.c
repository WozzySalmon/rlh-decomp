/* egg_spawner_init 0x12e078: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Egg spawner init (verified: disassembly): sets the model from the data block's first word, state 1, starts clip 1
 * and ticks the animation, and registers the spawner in egg_spawner_table (not in use) while fewer than 32 are
 * registered. Clears the word at +0x4c of its animation record (root_scale). */
#include "egg.h"
#include "gameplay.h"
#include "actor_update.h"

OWN(0x40f6d0, int egg_spawner_count);   /* spawners registered */

void egg_spawner_init(Actor *spawner)
{
    int n;

    actor_change_model(spawner, *(int *)(ACTOR_DATA(spawner)));
    ACTOR_STATE(spawner) = 1;
    actor_start_clip(spawner, 1, 1);
    actor_anim_tick(spawner);
    n = egg_spawner_count;
    if (n < 32) {
        egg_spawner_table[n].spawner = spawner;
        egg_spawner_table[n].used = 0;
        egg_spawner_count = n + 1;
    }
    *(int *)&spawner->anim->root_scale = 0;   /* the word at +0x4c, a float the original clears as a word */
}
