/* translucent_plugin_register 0x18a750: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers the translucent tree as an 8-byte RenderWare world plugin (id 0x31489f9) with translucent_plugin_construct and translucent_plugin_destruct, keeps the offset it returns in translucent_plugin_offset, and returns it (verified from the words). */
#include "engine_init.h"

OWN(0x4100d8, int translucent_plugin_offset);   /* the plugin data's offset in a world (verified use: the construct and destruct read it) */

int translucent_plugin_register(void)
{
    return translucent_plugin_offset = RpWorldRegisterPlugin(8, 0x31489f9, translucent_plugin_construct, translucent_plugin_destruct, 0);
}
