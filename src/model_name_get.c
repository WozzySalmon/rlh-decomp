/* model_name_get 0x1d33c0: The name string pointer in an object's name plugin, or 0.
 * Written this way to match: the two returns as one block at the end: object != 0 guarding the plugin return, then the
 * shared return 0. */
#include "renderware.h"

char *model_name_get(void *object)
{
    char *plugin;

    if (object != 0) {
        plugin = (char *)object + name_plugin_offset;
        if (plugin != 0)
            return *(char **)plugin;
    }
    return 0;
}
