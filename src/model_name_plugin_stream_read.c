/* model_name_plugin_stream_read 0x1d3238: byte for byte the original's (match_check.py: MATCH, 2026-11-13,
 * written).
 * The name plugin's stream-read callback for a RenderWare material. Reads the name's 16-bit length, allocates
 * length + 1 bytes, reads the name into them (the chunk's size minus the 2 length bytes) and ends it with 0. Then
 * it sets the plugin's second word, the surface kind that shots read: 0 with no texture, 1 with a texture but no
 * mask name, 2 with a mask name, 3 when the mask name starts with "CR_" (verified from the words; the "CR_" tag is
 * inferred from the port's impact.rs). The kind 1 is set at two branches that share one store, and kind 2 is
 * stored before the compare, so a failed compare leaves 2 (verified). Returns the stream. */
#include "model_name.h"
#include "save.h"
#include "mem.h"
#include "system.h"
#include "renderware.h"

OWN(0x410688, int name_plugin_offset);

void *model_name_plugin_stream_read(void *stream, int length, void *object)
{
    ModelNameData *plugin = (ModelNameData *)((char *)object + name_plugin_offset);
    ModelNameData *data;
    unsigned short name_length;
    char *texture;
    char *mask;
    int kind;

    RwStreamRead(stream, &name_length, 2);
    length -= 2;
    plugin->name = mem_alloc_tracked(name_length + 1);
    RwStreamRead(stream, plugin->name, length);
    plugin->name[length] = 0;
    texture = *(char **)object;
    object = (char *)object + name_plugin_offset;
    data = (ModelNameData *)object;
    if (texture == 0) {
        data->surface = 0;
        goto out;
    }
    mask = texture + 48;
    if (mask == 0) {
        kind = 1;
        goto store;
    }
    if (*mask == 0) {
        kind = 1;
        goto store;
    }
    data->surface = 2;
    if (strncasecmp(mask, "CR_", 3) != 0)
        goto out;
    kind = 3;
store:
    data->surface = kind;
out:
    return stream;
}
