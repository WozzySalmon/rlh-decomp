/* effects_init_pools 0x17cc40: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Inside memory layer 11 it builds the particle pipeline and the effect system's pools, each chained into
 * its free list: particles (96 bytes each, the first argument of them) with a sort array of 16 bytes a
 * particle, emitter runs (32 bytes, the second argument), instances (112 bytes, the third); then clears the
 * active list, fills the sine table and seeds the random numbers with the float 3.3415899 passed as its bit
 * pattern (verified from the words; argument roles from level_world_load's call, inferred). */
#include "effect.h"
#include "mem.h"
#include "level_data.h"


/* The emitter and instance pools' fields as words: the original reloads the pool pointer in each chaining
 * loop, which it can only do when the stores and the load have the same type (inferred; typed fields let
 * GCC keep the pointer in a register). Word 13 is emitter_pool, 14 instances, 16 emitter_free, 17
 * instance_free, 19 active. The chaining loops take that pointer as a local inside the loop body: only then
 * does the compiler copy the system address into the loop's own register, as the original does. */
#define SYS_WORD(i) (((int *)&effect_system)[i])

int effects_init_pools(int particles, int emitters, int instances)
{
    int i;
    union { float f; int i; } seed;

    particle_live = 0.0f;
    mem_layer_push(11, 0);
    particle_pipeline_create();
    effect_system.particle_pool = mem_alloc_tracked(particles * 96);
    effect_system.particle_count = particles;
    effect_system.sorted = mem_alloc_tracked(particles * 16);
    effect_system.particle_free = effect_system.particle_pool;
    effect_system.particle_free->prev_link = 0;
    for (i = 1; i < particles; i++) {
        Particle *p = &effect_system.particle_pool[i];

        p[-1].next = p;
        p->prev_link = 0;
    }
    effect_system.particle_pool[particles - 1].next = 0;
    SYS_WORD(16) = SYS_WORD(13) = (int)mem_alloc_tracked(emitters * 32);
    effect_system.emitter_count = emitters;
    {
        for (i = 1; i < emitters; i++) {
            int *s = (int *)&effect_system;
            int p = s[13] + i * 32;
            *(int *)(p - 12) = p;
        }
    }
    effect_system.emitter_pool[emitters - 1].next = 0;
    SYS_WORD(17) = SYS_WORD(14) = (int)mem_alloc_tracked(instances * 112);
    effect_system.instance_count = instances;
    {
        for (i = 1; i < instances; i++) {
            int *s = (int *)&effect_system;
            int p = s[14] + i * 112;
            *(int *)(p - 20) = p;
        }
    }
    {
        int *s = (int *)&effect_system;
        *(int *)(s[14] + instances * 112 - 20) = 0;
        s[19] = 0;
    }
    effect_sine_table_init();
    seed.f = 3.34158992767334f;
    effect_random_seed(seed.i);
    mem_layer_pop(11);
    return 0;
}
