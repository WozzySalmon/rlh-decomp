/* movie_audio_copy_spans_to_iop 0x156b20: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * copies the ring's two source ranges (src1 of len1 bytes, then src2 of
 * len2 bytes) into the IOP's two destination spans (p1 of n1 bytes, then p2 of n2 bytes) with sif_dma_copy_wait,
 * and returns the number of bytes it covers (verified: disassembly). When the sources are longer than the spans
 * together, the excess is cut from the end (len2 first, then len1). The copy is split at the boundary between the
 * spans: three transfers when the first span ends inside src1 or src2 (the cases below). The last four
 * arguments are in t0-t3. */
#include "movie_audio.h"

int movie_audio_copy_spans_to_iop(int p1, int n1, int p2, int n2, int src1, int len1, int src2, int len2)
{
    int total = len1 + len2;
    int excess;

    if (n1 + n2 < total) {
        excess = total - (n1 + n2);
        if (excess >= len2) {
            len1 -= excess - len2;
            len2 = 0;
            total = len1;
        } else {
            len2 -= excess;
            total = len1 + len2;
        }
    }
    if (len1 >= n1) {
        sif_dma_copy_wait(p1, (void *)src1, n1);
        sif_dma_copy_wait(p2, (void *)(src1 + n1), len1 - n1);
        sif_dma_copy_wait(p2 + len1 - n1, (void *)src2, len2);
    } else if (len2 >= n1 - len1) {
        sif_dma_copy_wait(p1, (void *)src1, len1);
        sif_dma_copy_wait(p1 + len1, (void *)src2, n1 - len1);
        sif_dma_copy_wait(p2, (void *)(src2 + n1 - len1), len2 - (n1 - len1));
    } else {
        sif_dma_copy_wait(p1, (void *)src1, len1);
        sif_dma_copy_wait(p1 + len1, (void *)src2, len2);
    }
    return total;
}
