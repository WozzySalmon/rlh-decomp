/* model_name_plugin_stream_write 0x1d31c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The name plugin's stream-write callback: writes the name's length as a 16-bit value, then the name's bytes, and
 * returns the stream. It takes strlen of the name a third time and drops the result (verified from the words). */
#include "model_name.h"
#include "system.h"

OWN(0x410688, int name_plugin_offset);

void *model_name_plugin_stream_write(void *stream, int length, char *object)
{
    char **plugin = (char **)(object + name_plugin_offset);
    short size;

    size = strlen(*plugin);
    RwStreamWrite(stream, &size, 2);
    RwStreamWrite(stream, *plugin, strlen(*plugin));
    strlen(*plugin);
    return stream;
}
