/* effects_unload_assets 0x17d238: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * stops every effect, then forgets the loaded definition tables (particles, emitters, effects: each pointer and
 * its count cleared when set), destroys the texture rasters, and frees the loaded mpps pack's copy (verified from
 * the words). */
#include "effect.h"
#include "level.h"
#include "save.h"

void effects_unload_assets(void)
{
    int i;

    effects_stop_all();
    if (effect_system.particle_defs != 0) {
        effect_system.particle_defs = 0;
        effect_system.particle_def_count = 0;
    }
    if (effect_system.emitter_defs != 0) {
        effect_system.emitter_defs = 0;
        effect_system.emitter_def_count = 0;
    }
    if (effect_system.effects != 0) {
        effect_system.effects = 0;
        effect_system.effect_count = 0;
    }
    if (effect_system.textures != 0) {
        for (i = 0; i < effect_system.texture_count; i++) {
            EffectTexture *t = effect_system.textures + i;
            RwRasterDestroy((void *)t->raster);
        }
        effect_system.textures = 0;
        effect_system.texture_count = 0;
    }
    if (effect_system.mpps_data != 0) {
        mem_free_tracked(effect_system.mpps_data);
        effect_system.mpps_data = 0;
    }
}
