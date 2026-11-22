/* gs_push_alpha_1: decomp-permuter's try (2026-11-22): 4 words differ from the original's, where src/gs_push_alpha_1.c has 5.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void gs_push_alpha_1(unsigned long alpha)
{
  u128 word;
  unsigned long hi;
  unsigned long long lo;
  rwsky_dma_ensure_packet_space(1, -2);
  lo = 0x1000000000008001UL;
  hi = 14UL;
  asm volatile("pcpyld %0, %2, %1" : "=r"(word) : "r"(lo), "r"(hi));
  *(((u128 *) dma_cursor)++) = word;
 do { lo = alpha; hi = 0x42UL; asm volatile("pcpyld %0, %2, %1" : "=r"(word) : "r"(lo), "r"(hi)); *(((u128 *) dma_cursor)++) = word; } while (0);
}
