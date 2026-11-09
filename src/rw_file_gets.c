/* rw_file_gets 0x15a040: UNCHECKED (match_check.py: NO MATCH, 27 word(s) differ, ours 83 words, original 83; the instructions are the original's but the saved registers are allocated differently: the original keeps the buffer in s3, the byte count loop index in s1 and the constant 10 in s4, ours the buffer in s4, the index in s2 and 10 in s3, and the shuffled registers move the memcpy argument setup).
 * fgets for the game's file record (verified: the words): asserts the buffer (skyfs.cpp line 437, "buffer") and the
 * record (438, "fptr"), reads size - 1 bytes with rw_file_read, returns 0 if nothing came. It then scans the bytes read:
 * on a newline it keeps the line up to and including it, ends it with a 0 and seeks the file back over the bytes read
 * past it; a carriage return followed by a newline is removed (the rest of the bytes move down one and the count drops).
 * If no newline turns up it returns the buffer unterminated (verified: the branches). */
#include "card.h"
#include "file.h"
#include "save.h"

char *rw_file_gets(char *buffer, int size, void *file)
{
    int count;
    int i;
    char *p;

    if (!buffer)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 437, "buffer");
    if (!file)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 438, "fptr");
    count = rw_file_read(buffer, 1, size - 1, file);
    i = 0;
    if (count == 0)
        return 0;
    if (count > 0) {
        p = buffer;
        for (;;) {
            if (*p == '\n') {
                i++;
                buffer[i] = 0;
                rw_file_seek(file, i - count, 1);
                return buffer;
            }
            if (*p == '\r' && i < count - 1 && p[1] == '\n') {
                memcpy(p, p + 1, count - i - 1);
                count--;
            } else {
                p++;
                i++;
            }
            if (!(i < count))
                break;
        }
    }
    return buffer;
}
