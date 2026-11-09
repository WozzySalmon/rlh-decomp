/* rw_file_interface_install 0x15a2b8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The file-interface plugin's constructor (verified: the words): remembers the plugin's offset in the engine instance (0x3dd000, which model_instance.h
 * calls render_camera, its first word), copies the engine's current file function table (RwOsGetFileInterface) to the plugin's slot as the default, then
 * puts the game's functions in the table: exists, open, close, read, write, gets, puts, eof, seek, and a two-word stub (rw_file_flush_stub) as flush; counts
 * the install up and returns the engine pointer it was given. */
#include "file.h"
#include "model_instance.h"

void *rw_file_interface_install(void *engine, int offset, int size)
{
    RwFileFunctions *iface;
    RwFileFunctions *saved;

    rw_file_plugin_offset = offset;
    iface = RwOsGetFileInterface();
    saved = (RwFileFunctions *)((char *)&render_camera + rw_file_plugin_offset);
    *saved = *iface;
    iface->exists = rw_file_exists;
    iface->open = rw_file_open;
    iface->close = rw_file_close;
    iface->read = rw_file_read;
    iface->write = rw_file_write;
    iface->gets = rw_file_gets;
    iface->puts = rw_file_puts;
    iface->eof = rw_file_eof;
    iface->seek = rw_file_seek;
    iface->flush = rw_file_flush_stub;
    rw_file_install_count++;
    return engine;
}
