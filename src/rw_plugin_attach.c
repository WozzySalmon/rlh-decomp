/* rw_plugin_attach 0x1cffa0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Registers the game's own file-interface plugin with RenderWare: a tail call (verified: `j`; declared void here,
 * the original may pass its result on, open). */
#include "engine_init.h"

void rw_plugin_attach(void)
{
    rw_file_interface_plugin_register();
}
