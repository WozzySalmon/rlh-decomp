/* rw_file_gets 0x15a040: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since a local new_var =
 * 1 (nudge) stands for every 1, the constants 10 and 13 are locals set before p, and the always-true else-if with
 * two equal arms keeps the block layout (nudge)).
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
    int new_var; /* nudge: a local that is always 1 (the permuter's), used for every 1 below; it changes the register order and nothing else (inferred) */

    if (!buffer)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 437, "buffer");
    new_var = 1;
    if (!file)
        __assert("C:/Projects/RunLikeHell/SOURCE/skyfs.cpp", 438, "fptr");
    count = rw_file_read(buffer, new_var, size - new_var, file);
    i = 0;
    if (count == 0)
        return 0;
    if (count > 0) {
        int lf = '\n';
        int cr = '\r';
        p = buffer;
        for (;;) {
            if (*p == lf) {
                i++;
                buffer[i] = 0;
                rw_file_seek(file, i - count, new_var);
                return buffer;
            }
            if (*p == cr && i < count - new_var && p[new_var] == lf) {
                memcpy(p, p + new_var, count - i - new_var);
                count--;
            } else if (new_var) { /* nudge: always true; the two arms below are the same by design (count > 0 here), they only steer the block layout */
                if (count) {
                    p++;
                    i++;
                } else {
                    p++;
                    i++;
                }
            }
            if (!(i < count))
                break;
        }
    }
    return buffer;
}
