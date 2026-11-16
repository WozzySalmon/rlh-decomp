/* hit_surface_word 0x1d33e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The surface word (+0x04) of the name plugin of an object whose first word is nonzero, else 0. */
#include "renderware.h"
#include "model_name.h"

int hit_surface_word(int *object)
{
    if (*object == 0)
        return 0;
    return ((ModelNameData *)((char *)object + name_plugin_offset))->surface;
}
