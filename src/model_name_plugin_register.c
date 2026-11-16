/* model_name_plugin_register 0x1d3358: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Registers the 8-byte name plugin (id 0x31489fe) with its constructor, destructor and no copy, keeps the offset
 * it gets, then registers its stream read, write and size callbacks; returns the offset (verified from the words).
 */
#include "model_name.h"

OWN(0x410688, int name_plugin_offset);

int model_name_plugin_register(void)
{
    name_plugin_offset = RpMaterialRegisterPlugin(8, 0x31489fe, model_name_plugin_construct, model_name_plugin_destruct, 0);
    RpMaterialRegisterPluginStream(0x31489fe, model_name_plugin_stream_read, model_name_plugin_stream_write, model_name_plugin_stream_size);
    return name_plugin_offset;
}
