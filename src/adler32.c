/* adler32 0x1641b8: zlib's Adler-32 checksum (moduli 65521, blocks of 5552 bytes); data == 0 gives 1. */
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
        unsigned int k = len < 5553 ? len : 5552;

        len -= k;
        while (k != 0) {
            s1 += *p++;
            s2 += s1;
            k--;
        }
        s1 %= 65521;
        s2 %= 65521;
    }
    return (int)(s1 | (s2 << 16));
}
