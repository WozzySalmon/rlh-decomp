/* fx_plugin_register 0x17f328: Registers the effects material plugin (fx_material_plugin_register) and returns its
 * result (verified from the words). */
#include "engine_init.h"
#include "renderware.h"

int fx_plugin_register(void)
{
    return fx_material_plugin_register();
}
