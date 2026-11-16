/* rw_plugins_init 0x1cffa8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Attaches the RenderWare plugins (world, user data, skin, collision, HAnim; the frame animation plugin after
 * selecting the true triangle-strip clipper) and the game's own (model name, matanim, effects, translucency), then
 * sets up the effect vertex pools (verified; return values unused). */
#include "engine_init.h"
#include "renderware.h"
#include "bsp.h"

void rw_plugins_init(void)
{
    RpWorldPluginAttach();
    rwsky_select_true_ts_clipper(1);
    rw_frameanim_plugin_attach();
    RpUserDataPluginAttach();
    RpSkinPluginAttach();
    RpCollisionPluginAttach();
    model_name_plugin_register();
    RpHAnimPluginAttach();
    matanim_plugin_noop();
    matanim_plugin_init();
    fx_plugin_register();
    translucent_plugin_register();
    fx_vertex_pools_init();
}
