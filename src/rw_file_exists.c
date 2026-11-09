/* rw_file_exists 0x159c10: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Whether a file can be opened: opens `name` with mode "r" through the engine's file table (RwOsGetFileInterface,
 * entry open), and if that gave a record closes it through the table's close entry and returns 1, else 0 (verified: the words;
 * the table is fetched again for the close). It is the game's replacement for the default exists entry. */
#include "file.h"

int rw_file_exists(const char *name)
{
    void *file;

    file = RwOsGetFileInterface()->open(name, "r");
    if (file) {
        RwOsGetFileInterface()->close(file);
        return 1;
    }
    return 0;
}
