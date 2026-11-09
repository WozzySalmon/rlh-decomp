/* rw_file_read 0x159c70: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * fread for the game's file record (verified: the words). The bytes wanted (size * count) are cut to what is left in the file;
 * first they come from the 0xa000-byte buffer when anything is buffered (a memcpy from the offset the record's
 * buffered word gives; the position and that offset move on); the rest is read straight into the caller's memory when it is
 * over 0x9fff bytes (the sceRead result, 0 if negative; the -1 of that test is held in a variable, which is the only way to get the original's slt then movn), else the buffer is refilled with a 0xa000-byte sceRead and the
 * rest copied from its start (the buffered offset becomes the bytes copied). Returns the bytes done divided by the item
 * size (unsigned divide, no check but the break). */
#include "file.h"
#include "system.h"

int rw_file_read(void *buffer, int size, int count, void *file)
{
    int bytes;
    int done;
    int got;
    int minus_one = -1;
    char *out;

    out = buffer;
    bytes = size * count;
    done = 0;
    if (RWFILE_POSITION(file) + bytes > RWFILE_LENGTH(file))
        bytes = RWFILE_LENGTH(file) - RWFILE_POSITION(file);
    if (RWFILE_BUFFERED(file) <= 0x9fff && bytes > 0) {
        done = RWFILE_BUFFER_SIZE - RWFILE_BUFFERED(file);
        if ((unsigned int)bytes < (unsigned int)done)
            done = bytes;
        memcpy(out, (char *)file + RWFILE_BUFFERED(file), done);
        out += done;
        RWFILE_BUFFERED(file) += done;
        RWFILE_POSITION(file) += done;
    }
    if (bytes != done) {
        bytes -= done;
        if ((unsigned int)bytes > 0x9fff) {
            got = sceRead(RWFILE_HANDLE(file), out, bytes);
            bytes = 0;
            if (got > minus_one)
                bytes = got;
        } else {
            sceRead(RWFILE_HANDLE(file), file, RWFILE_BUFFER_SIZE);
            memcpy(out, file, bytes);
            RWFILE_BUFFERED(file) = bytes;
        }
        done += bytes;
        RWFILE_POSITION(file) += bytes;
    }
    return (unsigned int)done / size;
}
