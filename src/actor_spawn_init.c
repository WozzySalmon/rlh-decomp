/* actor_spawn_init 0x104090: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Init of the actor-spawn entity (its data is the SpawnerData of scriptent.h): clears the counter (+0x90); with a
 * spawn mode set (+0x64) allocates the four-slot table (32 bytes, 8 a slot) into +0x88, empties every slot's actor
 * and, in mode 3, marks slot 0 with -1 (inferred meaning); gives the actor the model group in the word at +0x38 unless
 * it is 0 or 537 to 548 (inferred: the word is also what SpawnerData calls clip_pending); then arms the entity
 * (scriptent_init_common, a tail call) (verified: disassembly). */
#include "spawner.h"

void actor_spawn_init(Actor *actor)
{
    SpawnerData *d = SPAWNER(actor);
    SpawnSlot *slots;
    unsigned int i;

    d->counter = 0;
    if (d->mode) {
        slots = (SpawnSlot *)mem_alloc_tracked(32);
        d->slots = slots;
        for (i = 0; i < 4; i++)
            slots[i].actor = 0;
        if (d->mode == 3)
            slots[0].actor = (Actor *)-1;
    }
    if (d->clip_pending != 0 && (unsigned int)(d->clip_pending - 537) >= 12)
        actor_change_model(actor, d->clip_pending);
    scriptent_init_common(actor);
}
