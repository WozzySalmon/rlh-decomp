/* hit_surface_word 0x1d33e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The second word of the plugin of an object whose first word is nonzero, else 0. */
#include "renderware.h"

int hit_surface_word(int *object)
{
    if (*object == 0)
        return 0;
    return *(int *)((char *)object + name_plugin_offset + 4);
}
