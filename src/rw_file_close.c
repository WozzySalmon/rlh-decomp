/* rw_file_close 0x159b90: UNCHECKED (match_check.py: NO MATCH, 1 word differs, ours 31 words, original 31; the second test of the record after the assert is an unconditional `beq zero,zero` here, the original's is `beq s0,zero`).
 * Closes a file record: asserts it is not null (skyfs.cpp line 214, "fptr"), returns -1 for a null record or when no file
 * is open, else closes the handle, frees the record, counts the open file down (rw_file_open_count, this file's own
 * gp-relative word) and returns 0 (verified: the words). The compiler knows the record is null after the assert call and
 * drops the test; the original kept it (open). */
#include "card.h"
#include "file.h"
#include "save.h"

OWN(0x40fa50, int rw_file_open_count);

int rw_file_close(void *file)
{
    if (!file)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 214, "fptr");
    if (!file)
        return -1;
    if (rw_file_open_count) {
        sceClose(RWFILE_HANDLE(file));
        mem_free_tracked(file);
        rw_file_open_count--;
        return 0;
    }
    return -1;
}
