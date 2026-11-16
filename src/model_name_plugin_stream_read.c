/* model_name_plugin_stream_read 0x1d3238: byte for byte the original's (match_check.py: MATCH, 2026-11-13,
 * written).
 * The name plugin's stream-read callback for a RenderWare material. It reads the name's 16-bit length, allocates
 * length + 1 bytes, reads the chunk's size minus the 2 length bytes into them and ends the name with 0. Then it
 * sets the plugin's second word, the surface kind that shots read: 0 with no texture, 1 when the texture's mask
 * name is missing or empty, 2 with a mask name, and 3 when that name starts with "CR_" (verified from the words;
 * the tag is inferred from the port's impact.rs). It returns the stream. */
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

    RwStreamRead(stream, &name_length, 2);
    length -= 2;
    plugin->name = mem_alloc_tracked(name_length + 1);
    RwStreamRead(stream, plugin->name, length);
    plugin->name[length] = 0;
    texture = (char *)((RpMaterial *)object)->texture;
    object = (char *)object + name_plugin_offset;
    data = (ModelNameData *)object;
    if (texture == 0) {
        data->surface = 0;
    } else {
        mask = ((RwTexture *)texture)->mask;
        if (mask == 0 || *mask == 0) {
            data->surface = 1;
        } else {
            data->surface = 2;
            if (strncasecmp(mask, "CR_", 3) == 0)
                data->surface = 3;
        }
    }
    return stream;
}
