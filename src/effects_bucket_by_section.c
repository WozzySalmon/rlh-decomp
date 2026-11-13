/* effects_bucket_by_section 0x18a6b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written,
 * since the section record is written as the array subscript twice: GCC common-subexpressions it into one load and
 * one multiply, and the index keeps v0; a named WorldSection pointer local gave the table's base v0 instead).
 * Walks the live effects and pushes each one onto its world section's translucent chain (the plugin data's +0x04,
 * linked through EffectInstance.sort_next), so that the draw can walk a section's effects; an effect whose
 * section is -1, or whose section has no world loaded, is skipped (verified from the words; the chain's role is
 * inferred from effect_depth_sort, which walks sort_next). */
#include "effect.h"
#include "world.h"
#include "engine_init.h"
#include "bsp.h"

void effects_bucket_by_section(void)
{
    EffectInstance *effect;
    TranslucentTree *data;
    int index;

    effect = effect_system.active;
    while (effect != 0) {
        index = effect->section;
        if (index != -1) {
            if (world_sections[index].world != 0) {
                data = (TranslucentTree *)fx_geometry_plugin_data(world_sections[index].world);
                if (data != 0) {
                    effect->sort_next = data->effects;
                    data->effects = effect;
                }
            }
        }
        effect = effect->next;
    }
}
