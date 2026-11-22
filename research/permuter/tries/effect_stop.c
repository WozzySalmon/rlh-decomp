/* effect_stop: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/effect_stop.c had 19 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void effect_stop(int handle, int particles_too)
{
  EffectInstance *instance = effect_ptr_from_handle(handle);
  Particle *particle;
  EmitterRun *emitter;
  EffectInstance **new_var;
  EmitterRun *next_emitter;
  if (instance == 0)
  {
    return;
  }
  if (particles_too & 1)
  {
    particle = instance->particles;
    while (particle != 0)
    {
      Particle *next = particle->next;
      particle_free(particle);
      particle = next;
    }

  }
  emitter = instance->emitters;
  while (emitter != 0)
  {
    next_emitter = emitter->next;
    emitter_free(emitter);
    emitter = next_emitter;
  }

  instance->emitters = 0;
  if (instance->particles != 0)
  {
    return;
  }
  if (instance->prev != 0)
  {
    instance->prev->next = instance->next;
  }
  else
  {
    effect_system.active = instance->next;
  }
  if (instance->next != 0)
  {
    (*(new_var = &instance))->next->prev = instance->prev;
  }
  instance->prev = 0;
  effect_instance_free(instance);
}
