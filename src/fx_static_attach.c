/* fx_static_attach 0x181618: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * When the material exists and the growth pipeline exists, registers the material's record; if registering failed (returned 0) the material's pipeline word (+0x6c) is set to the growth pipeline. Returns the material (verified from the words; roles inferred). */
#include "fx_static.h"

OWN(0x41007c, void *fx_static_pipeline);   /* the growth effect's pipeline (verified use; role inferred) */

void *fx_static_attach(void *material, void *record)
{
    if (material != 0 && fx_static_pipeline != 0) {
        if (fx_static_register_instance(material, record) == 0)
            *(void **)((char *)material + 0x6c) = fx_static_pipeline;
    }
    return material;
}
