/* model_name_get 0x1d33c0: the name string pointer in an object's name plugin, or 0. */
#include "renderware.h"

char *model_name_get(void *object)
{
    char *plugin;

    if (object == 0)
        return 0;
    plugin = (char *)object + name_plugin_offset;
    if (plugin == 0)
        return 0;
    return *(char **)plugin;
}
