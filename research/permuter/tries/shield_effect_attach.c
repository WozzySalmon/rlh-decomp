/* shield_effect_attach: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/shield_effect_attach.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void shield_effect_attach(Actor *actor, void *atomic, unsigned int colour, int count, float a, float b)
{
  int e;
  char *new_var;
  int new_var2;
  for (e = 0; e < 4; e++)
  {
    if ((!shield_effects[e].owner) || (shield_effects[e].owner == actor))
    {
      break;
    }
  }

  if (e == 4)
  {
    printf("[ShieldFxSetParams]\tERROR : Two many actors with shields (limit = %d)\n", 4);
    return;
  }
  if (atomic)
  {
    shield_effects[e].flash_count = count;
    shield_effects[e].owner = actor;
    *((void **) (((char *) (&shield_effects[e])) + 0x164)) = atomic;
    *((unsigned int *) (inline_fn(0x14) + (e * ((int) (sizeof(shield_effects[0])))))) = count;
    ((ShieldEffectParams *) (&shield_effects[e]))->a = a;
    *((float *) (inline_fn(4) + (e * ((int) (sizeof(shield_effects[0])))))) = colour & 0xff;
    new_var2 = 0xb8;
    *((float *) (inline_fn(8) + (e * ((int) (sizeof(shield_effects[0])))))) = (colour >> 8) & 0xff;
    *((float *) (inline_fn(12) + (e * ((int) (sizeof(shield_effects[0])))))) = (colour >> 16) & 0xff;
    *((float *) (inline_fn(16) + (e * ((int) (sizeof(shield_effects[0])))))) = (colour >> 24) & 0xff;
    new_var = ((char *) (&shield_effects[e])) + new_var2;
    shield_effects[e].active = 1;
    *((float *) new_var) = b;
  }
  else
  {
    printf("[ShieldFxSetParams]\tERROR : NULL atomic!\n");
  }
}
