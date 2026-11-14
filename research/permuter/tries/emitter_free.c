/* emitter_free: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/emitter_free.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void emitter_free(EmitterRun *run)
{
  run->next = effect_system.emitter_free;
 do { } while (0);
  effect_system.emitter_free = run;
}
