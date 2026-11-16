/* fx_material_attach_skinned_pipeline 0x17f430: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * when there is a material and the skinned effects pipeline exists, sets the material's pipeline word (+0x6c) to
 * it and copies the 8-byte plugin data in; returns the material (verified from the words; the pipeline word's role
 * inferred). */
#include "renderware.h"

OWN(0x410048, void *fx_skinned_pipeline);    /* the skinned effects pipeline (verified use; role inferred) */

void *fx_material_attach_skinned_pipeline(void *material, FxMaterialData *data)
{
    if (material != 0 && fx_skinned_pipeline != 0) {
        *(void **)((char *)material + 0x6c) = fx_skinned_pipeline;
        *(FxMaterialData *)fx_material_plugin_data(material) = *data;
    }
    return material;
}
