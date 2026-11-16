/* effects_shutdown 0x17d328: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * unloads the assets, frees the particle pool and its sort array, the emitter pool and the instance pool (each
 * pointer and size cleared), destroys the particle pipeline and clears the active and free-list heads (verified
 * from the words). */
#include "effect.h"
#include "level.h"
#include "save.h"

void effects_shutdown(void)
{
    effects_unload_assets();
    if (effect_system.particle_pool != 0) {
        mem_free_tracked(effect_system.particle_pool);
        effect_system.particle_pool = 0;
        effect_system.particle_count = 0;
    }
    if (effect_system.sorted != 0) {
        mem_free_tracked(effect_system.sorted);
        effect_system.sorted = 0;
    }
    if (effect_system.emitter_pool != 0) {
        mem_free_tracked(effect_system.emitter_pool);
        effect_system.emitter_pool = 0;
        effect_system.emitter_count = 0;
    }
    if (effect_system.instances != 0) {
        mem_free_tracked(effect_system.instances);
        effect_system.instances = 0;
        effect_system.instance_count = 0;
    }
    particle_pipeline_destroy();
    effect_system.particle_free = 0;
    effect_system.emitter_free = 0;
    effect_system.instance_free = 0;
    effect_system.active = 0;
}
