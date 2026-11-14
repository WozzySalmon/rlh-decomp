/* mem_system_init: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/mem_system_init.c had 59 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void mem_system_init(int create_layers)
{
  unsigned int n;
  int i;
  MemState *state;
  MemBlock *block;
  memset(&mem_state, 0, 328);
  n = 18000;
  do
  {
    mem_hash_shift++;
    n >>= 1;
  }
  while (n > 256);
  state = &mem_state;
  ((unsigned int *) state)[2] = mem_probe_largest_heap_size();
  block = memalign(64, ((unsigned int *) state)[2] - 16384);
  ((unsigned int *) state)[1] = (unsigned int) block;
  state->main_heap = block;
  mem_heap_init(block, ((unsigned int *) state)[2] - 16384);
  state->total_used = ((unsigned int *) state)[1];
  if (create_layers)
  {
    unsigned int *peak = &state->peak[0];
    int *sizes = &heap_state[0];
    for (i = 0; i < 7; i++, peak++, sizes++)
    {
      if (*sizes)
      {
        ((MemBlock **) peak)[-39] = mem_layer_create(i, *sizes, 16);
        mem_heap_init(((MemBlock **) peak)[-39], *sizes);
      }
      else
      {
        ((MemBlock **) peak)[-39] = (&mem_state)->main_heap;
      }
      *peak = 0;
    }

  }
  mem_state.table = mem_alloc_aligned_tracked(64, 0x34bc0);
  mem_tracking_add((unsigned int) mem_state.table, 0x34bc0, 0);
  memset(mem_state.table, 0, 0x34bc0);
}
