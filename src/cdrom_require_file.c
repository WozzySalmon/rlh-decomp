/* cdrom_require_file 0x1b37e8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Loads the IOP module `name` from the disc; logs the module name on success, and on failure
 * logs "Cannot load" with the path and hangs in an endless loop (inferred: function-notes; the success message reads "load '%s'" verified). */
#include "system.h"
#include "file.h"

void cdrom_require_file(const char *name)
{
    char path[112];

    cdrom_path_build(name, path);
    if (sceSifLoadModule(path, 0, 0) < 0) {
        debug_printf("Cannot load '%s'\n", path);
        for (;;) {
        }
    }
    debug_printf("load '%s'\n", name);
}
