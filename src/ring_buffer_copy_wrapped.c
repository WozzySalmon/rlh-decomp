/* ring_buffer_copy_wrapped 0x1cf9d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Copies src1 (off bytes) then src2 (len2 bytes) as one run into a destination of two spans, dst1 (len1 bytes)
 * then dst2 (total - len1 bytes), returning off + len2, or 0 when that is more than len1 + total (inferred: the
 * copy cases are verified from the disassembly; parameter names inferred). */
#include "ring_buffer.h"
#include "save.h"

int ring_buffer_copy_wrapped(char *dst1, int len1, char *dst2, int total, char *src1, int off, char *src2, int len2)
{
    int end = off + len2;
    int rest;

    if (len1 + total < end)
        return 0;
    if (off >= len1) {
        memcpy(dst1, src1, len1);
        memcpy(dst2, src1 + len1, off - len1);
        memcpy(dst2 + off - len1, src2, len2);
        return end;
    }
    rest = len1 - off;
    if (len2 >= rest) {
        memcpy(dst1, src1, off);
        memcpy(dst1 + off, src2, rest);
        memcpy(dst2, src2 + len1 - off, len2 - rest);
    } else {
        memcpy(dst1, src1, off);
        memcpy(dst1 + off, src2, len2);
    }
    return end;
}
