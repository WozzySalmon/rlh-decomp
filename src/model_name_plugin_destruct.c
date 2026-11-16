/* model_name_plugin_destruct 0x1d3180: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * The name plugin's destructor for a RenderWare material: frees the name string when the plugin is registered
 * (offset above 0) and the object has a name, and returns the object (verified from the words; the name pointer is
 * not cleared). */
#include "model_name.h"
#include "save.h"

OWN(0x410688, int name_plugin_offset);

void *model_name_plugin_destruct(void *object)
{
    char *name;

    if (name_plugin_offset > 0) {
        name = *(char **)((char *)object + name_plugin_offset);
        if (name != 0)
            mem_free_tracked(name);
    }
    return object;
}
