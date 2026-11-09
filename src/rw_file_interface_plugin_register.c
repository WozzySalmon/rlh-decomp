/* rw_file_interface_plugin_register 0x15a4a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Registers the game's file interface with RenderWare as an engine plugin of 0x2c bytes (the size of the file function
 * table) whose constructor and destructor are rw_file_interface_install and rw_file_interface_restore; returns whether
 * the registration gave a non-negative offset (verified: the words). The plugin id is this file's own gp-relative word.
 * The result is compared with -1 held in a variable (a constant gives different instructions: inferred). */
#include "engine_init.h"
#include "file.h"

OWN(0x40fa54, int rw_file_plugin_id);

int rw_file_interface_plugin_register(void)
{
    int offset;
    int minus_one = -1;

    offset = RwEngineRegisterPlugin(44, rw_file_plugin_id, rw_file_interface_install, rw_file_interface_restore);
    return offset > minus_one;
}
