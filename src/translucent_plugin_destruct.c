/* translucent_plugin_destruct 0x18a438: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 22 words,
 * original 22; the copy of object for the two returns is in s0 where the original has s1 (data takes s0 there),
 * which moves the saves; 2026-11-20: was a forced match, its register pin dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: written.
 * The world plugin's destructor: when the plugin is registered, frees the
 * section's translucent tree with bsp_tree_free and clears the pointer, then returns the object (verified from the
 * words). The plugin data's first word is the tree root; its second (the section's effect instances) is left alone.
 * The offset is reached gp-relative here, so this file owns it. */
#include "engine_init.h"
#include "bsp.h"

OWN(0x4100d8, int translucent_plugin_offset);

void *translucent_plugin_destruct(void *object, int offset, int size)
{
    void *result = object;

    if (translucent_plugin_offset > 0) {
        char *data = fx_geometry_plugin_data(object);

        if (*(BspNode **)data == 0)
            return result;
        bsp_tree_free(*(BspNode **)data);
        *(BspNode **)data = 0;
    }
    return result;
}
