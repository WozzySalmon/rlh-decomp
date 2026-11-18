/* rw_file_eof 0x15a258: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Whether the file position has reached the length: 1 when position >= length (verified: the words). Asserts the
 * record is not null (skyfs.cpp line 532, "fptr"). The export's range runs on past the function: a second routine at
 * +0x58 (0x15a2b0, two words: `jr ra; v0 = 0`) is the stub rw_file_interface_install puts in the table as its flush entry
 * (rw_file_flush_stub, in file.h; not written: it is part of this range). */
#include "card.h"
#include "file.h"

int rw_file_eof(void *file)
{
    if (!file)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 532, "fptr");
    return !(RWFILE_POSITION(file) < RWFILE_LENGTH(file));
}

/* rw_file_flush_stub 0x15a2b0 (no export entry: in rw_file_eof's range): the stub the game installs as the file
 * table's flush; returns 0 (verified: jr ra, v0 = 0). */
int rw_file_flush_stub(void *file)
{
    return 0;
}
