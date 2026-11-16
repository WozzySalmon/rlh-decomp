/* adler32 0x1641b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since zlib's 16-byte unrolled
 * block (DO16), k as int with the ternary's unsigned arms (sltiu+movn), and the return as (s2 << 16) | s1).
 * zlib's Adler-32 checksum (moduli 65521, blocks of 5552 bytes); data == 0 gives 1. */
#include "automap.h"

unsigned int adler32(unsigned int adler, const void *data, int length)
{
    const unsigned char *p = data;
    unsigned long s1 = adler & 0xffff;          /* 64-bit like the original: its % is __umoddi3 */
    unsigned long s2 = (adler >> 16) & 0xffff;
    unsigned int len = length;

    if (p == 0)
        return 1;
    while (len != 0) {
        int k = len < 5553 ? len : 5552;

        len -= k;
        while (k >= 16) {                       /* zlib's DO16: sixteen bytes a pass */
            s1 += p[0];  s2 += s1;
            s1 += p[1];  s2 += s1;
            s1 += p[2];  s2 += s1;
            s1 += p[3];  s2 += s1;
            s1 += p[4];  s2 += s1;
            s1 += p[5];  s2 += s1;
            s1 += p[6];  s2 += s1;
            s1 += p[7];  s2 += s1;
            s1 += p[8];  s2 += s1;
            s1 += p[9];  s2 += s1;
            s1 += p[10]; s2 += s1;
            s1 += p[11]; s2 += s1;
            s1 += p[12]; s2 += s1;
            s1 += p[13]; s2 += s1;
            s1 += p[14]; s2 += s1;
            s1 += p[15]; s2 += s1;
            p += 16;
            k -= 16;
        }
        if (k != 0) do {
            s1 += *p++;
            s2 += s1;
        } while (--k);
        s1 %= 65521;
        s2 %= 65521;
    }
    return (int)((s2 << 16) | s1);
}
