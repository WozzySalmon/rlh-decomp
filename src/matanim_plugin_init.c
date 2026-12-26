/* matanim_plugin_init 0x1511f0: Registers the material-animation plugin and returns 1 (verified). */
#include "engine_init.h"
#include "matanim.h"

int matanim_plugin_init(void)
{
    matanim_plugin_register();
    return 1;
}
