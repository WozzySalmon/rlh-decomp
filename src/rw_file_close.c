/* rw_file_close 0x159b90: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Closes a file record: asserts it is not null (skyfs.cpp line 214, "fptr"), returns -1 for a null record or when no file
 * is open, else closes the handle, frees the record, counts the open file down (rw_file_open_count, this file's own
 * gp-relative word) and returns 0 (verified: the words). The null test after the assert reads fptr, a local copy of the
 * record: tested through the parameter alone the compiler folds it to an unconditional branch, while the original
 * keeps `beq s0,zero,<return -1>` there (inferred: the original's source tested the copy; the rest is the same). */
#include "card.h"
#include "file.h"
#include "save.h"

OWN(0x40fa50, int rw_file_open_count);

int rw_file_close(void *file)
{
    void *fptr = file;

    if (!file)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 214, "fptr");
    if (!fptr)
        return -1;
    if (rw_file_open_count) {
        sceClose(RWFILE_HANDLE(file));
        mem_free_tracked(file);
        rw_file_open_count--;
        return 0;
    }
    return -1;
}
