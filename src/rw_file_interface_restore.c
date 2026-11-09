/* rw_file_interface_restore 0x15a400: UNCHECKED (match_check.py: NO MATCH, 20 word(s) differ, ours 42 words, original 42; the right instructions with other registers: the original adds the loaded plugin offset into a0 and the engine instance's address sits in v1, ours the other way round, so the 11 table-copy loads and stores use other registers).
 * The file-interface plugin's destructor (verified: the words): copies the default table the constructor saved at
 * the plugin's offset in the engine instance (0x3dd000, which model_instance.h calls render_camera, its first word) back
 * over the engine's file function table, counts the install down and returns the engine pointer it was given. */
#include "file.h"
#include "model_instance.h"

void *rw_file_interface_restore(void *engine, int offset, int size)
{
    RwFileFunctions *iface;
    RwFileFunctions *saved;

    iface = RwOsGetFileInterface();
    saved = (RwFileFunctions *)((char *)&render_camera + rw_file_plugin_offset);
    *iface = *saved;
    rw_file_install_count--;
    return engine;
}
