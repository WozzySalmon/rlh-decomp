/* matanim_cmd_add_frame_texture 0x1506f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * loader command: appends a texture (found or loaded by name) to the frames of the flip entry being built; when
 * the builder has no frames yet it first takes the material's first word (its texture) as the entry's texture and
 * that texture's first word as frame 0, and counts it. Does nothing for a null material (verified from the words;
 * the field roles from matanim.h). */
#include "matanim.h"
#include "renderware.h"

void matanim_cmd_add_frame_texture(void *material, char *name)
{
    if (material) {
        if (matanim_flip_builder.count == 0) {
            void *texture = ((RpMaterial *)material)->texture;
            void *first = ((RwTexture *)texture)->raster;

            matanim_flip_builder.texture = texture;
            matanim_flip_builder.rasters[0] = first;
            matanim_flip_builder.count++;
        }
        matanim_flip_builder.rasters[matanim_flip_builder.count] = matanim_find_or_load_texture(name);
        matanim_flip_builder.count++;
    }
}
