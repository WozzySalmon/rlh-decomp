/* ipu_ring_get_write_spans: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/ipu_ring_get_write_spans.c has 29.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void ipu_ring_get_write_spans(IpuRing *ring, char **ptr1, int *len1, char **ptr2, int *len2)
{
  int free_bytes;
  int new_var2;
  char *new_var;
  int start;
  int to_end;
  WaitSema(ring->sema);
  free_bytes = ((ring->sector_count - (new_var2 = ring->used_sectors + 2)) << 11) - ring->partial_bytes;
  start = ((ring->read_sector + ring->used_sectors) << 11) + ring->partial_bytes;
  start = start % ring->size_bytes;
  to_end = ring->size_bytes - start;
  if (!(to_end < free_bytes))
  {
    *len1 = free_bytes;
    *len2 = 0;
    *ptr1 = ring->buffer + start;
    *ptr2 = 0;
  }
  else
  {
    *len1 = to_end;
    *ptr1 = (new_var = ring->buffer) + start;
    *ptr2 = new_var;
    *len2 = free_bytes - (ring->size_bytes - start);
  }
  SignalSema(ring->sema);
}
