/* emitter_free: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/emitter_free.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void emitter_free(EmitterRun *run)
{
  run->next = effect_system.emitter_free;
 do { } while (0);
  effect_system.emitter_free = run;
}
