/* translucent_plugin_destruct 0x18a438: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * The world plugin's destructor: when the plugin is registered, frees the
 * section's translucent tree with bsp_tree_free and clears the pointer, then returns the object (verified from the
 * words). The plugin data's first word is the tree root; its second (the section's effect instances) is left alone.
 * The offset is reached gp-relative here, so this file owns it. */
#include "engine_init.h"
#include "bsp.h"

OWN(0x4100d8, int translucent_plugin_offset);

void *translucent_plugin_destruct(void *object, int offset, int size)
{
    /* nudge: the copy of object the two returns use is $17 in the original (data takes $16); the allocator puts it
     * in $16 on priority alone. */
    register void *result asm("$17") = object;

    if (translucent_plugin_offset > 0) {
        char *data = fx_geometry_plugin_data(object);

        if (*(BspNode **)data == 0)
            return result;
        bsp_tree_free(*(BspNode **)data);
        *(BspNode **)data = 0;
    }
    return result;
}
