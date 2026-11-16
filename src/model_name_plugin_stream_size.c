/* model_name_plugin_stream_size 0x1d3320: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The name plugin's stream-size callback: the name's length plus 2 (the 16-bit length), or 0 when the object has
 * no name (verified from the words). */
#include "model_name.h"
#include "system.h"

OWN(0x410688, int name_plugin_offset);

int model_name_plugin_stream_size(char *object)
{
    char *name = *(char **)(object + name_plugin_offset);

    return name ? strlen(name) + 2 : 0;
}
