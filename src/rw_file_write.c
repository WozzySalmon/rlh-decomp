/* rw_file_write 0x159dd0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * fwrite for the game's file record: writes size * count bytes straight through sceWrite to the handle (after asserting the
 * buffer, skyfs.cpp line 341 "addr", and the record, line 342 "fptr"); -1 from the write returns 0; otherwise the position
 * moves on by the bytes written, the length is raised if the position passed it, and it returns the bytes written divided
 * by the item size (unsigned divide), 0 for a size of 0 (verified: the words). */
#include "card.h"
#include "file.h"

int rw_file_write(const void *buffer, int size, int count, void *file)
{
    int bytes;
    int written;

    bytes = size * count;
    if (!buffer)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 341, "addr");
    if (!file)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 342, "fptr");
    written = sceWrite(RWFILE_HANDLE(file), buffer, bytes);
    if (written == -1)
        return 0;
    RWFILE_POSITION(file) += written;
    if (RWFILE_LENGTH(file) < RWFILE_POSITION(file))
        RWFILE_LENGTH(file) = RWFILE_POSITION(file);
    if (size)
        return (unsigned int)written / (unsigned int)size;
    return 0;
}
