/* wave_pool_init: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/wave_pool_init.c had 13 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void wave_pool_init(void)
{
  void *model;
  char *new_var;
  WaveRing *next;
  WaveRing *ring;
  int i;
  WaveSystem *new_var2;
  ring = (WaveRing *) (&wave_system);
  wave_system.free = ring;
  wave_system.active = 0;
  i = 8;
  do
  {
    next = (WaveRing *) (((char *) ring) + 0x80);
    ring->prev = 0;
    ring->next = next;
    ring = next;
  }
  while ((--i) >= 0);
  model = model_records[707].clump;
  ring->next = 0;
  new_var2 = &wave_system;
  ring->prev = 0;
  new_var = ((char *) new_var2) + 0x508;
  *((void **) new_var) = model;
  actor_fx_pipeline_set(model, 0.03f, 0x80808080);
}
