/* anim_find_skin_global_cb 0x19a8d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * RenderWare atomic callback: stores the atomic's geometry skin (atomic +0x18 is its geometry) in
 * anim_bind_instance and returns the atomic while it has none (the walk goes on), 0 once found. */
#include "anim_hierarchy_types.h"

void *anim_find_skin_global_cb(void *atomic, void *data)
{
    void *skin = RpSkinGeometryGetSkin(*(void **)((char *)atomic + 0x18));

    anim_bind_instance = skin;
    return skin ? 0 : atomic;
}
