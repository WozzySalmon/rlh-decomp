/* matanim_find_material_by_texture 0x150320: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * Finds the material that uses the texture called name: in a section's world (sections below 31), else in the
 * clumps of the level's model table. */
#include "matanim.h"
#include "renderware.h"
#include "anim.h"

void *matanim_find_material_by_texture(char *name, int section)
{
    MatanimSearch search;
    int i;

    search.name = name;
    search.found = 0;
    search.material = 0;
    if (section < 31) {
        void *world = world_sections[section].world;
        if (world)
            RpWorldForAllMaterials(world, matanim_material_match_texture_cb, &search);
    } else {
        for (i = 0; i < 774; i++) {
            if (model_records[i].clump)
                RpClumpForAllAtomics(model_records[i].clump, matanim_atomic_match_texture_cb, &search);
            if (search.found)
                break;
        }
    }
    return search.material;
}
