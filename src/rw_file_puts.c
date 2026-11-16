/* rw_file_puts 0x15a190: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Writes a string to the file: asserts the string and the record (skyfs.cpp lines 501 "buffer" and 502 "fptr"),
 * writes strlen bytes straight through sceWrite to the handle, and returns -1 if that failed; otherwise it moves
 * the position on by the bytes written, raises the length if the position passed it, and returns the bytes
 * written, or -1 if that was not the whole string (verified: the words).
 * The goto to done is needed for the match: a plain `if (length != written) return -1;` before a shared
 * `return written;` differs in 2 words, the `written == -1` test's branch target and its delay slot. */
#include "card.h"
#include "file.h"
#include "system.h"

int rw_file_puts(const char *text, void *file)
{
    int length;
    int written;

    if (!text)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 501, "buffer");
    if (!file)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 502, "fptr");
    length = strlen(text);
    written = sceWrite(RWFILE_HANDLE(file), text, length);
    if (written != -1) {
        RWFILE_POSITION(file) += written;
        if (RWFILE_LENGTH(file) < RWFILE_POSITION(file))
            RWFILE_LENGTH(file) = RWFILE_POSITION(file);
        if (length == written)
            goto done;
    }
    return -1;
done:
    return written;
}
