/* footprint_trail_for: decomp-permuter's try (2026-11-22): 5 words differ from the original's, where src/footprint_trail_for.c has 53.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
FootprintTrail *footprint_trail_for(Actor *creature, Actor *puddle)
{
  FootprintTrail *found = 0;
  int oldest_index = 0;
  unsigned int oldest = 0xffffffff;
  int i;
  char *d;
  int one;
  unsigned int now;
  if ((((creature->kind != 0x05) && (creature->type != 3)) && (creature->type != 0x19)) && (creature->type != 0x1a))
  {
    return 0;
  }
  i = 0;
  next:
  {
 do { if (footprint_trails[i].claimed_at < oldest) { oldest = footprint_trails[i].claimed_at; oldest_index = i; } if (footprint_trails[i].creature == creature) { if (footprint_trails[i].puddle == puddle) { found = &footprint_trails[i]; found->in_use = 1; } else { footprint_trails[i].in_use = 0; } } i++; } while (0);
    if ((i < 8) && (!found))
    {
      goto next;
    }
  }

  if (!found)
  {
    found = &footprint_trails[oldest_index];
    d = ((char *) puddle) + 0x168;
    found->step = *((float *) (d + 0x20));
    found->puddle = puddle;
    found->field_0c = *((float *) (d + 0x1c));
    found->creature = creature;
    found->colour_r = *((unsigned char *) (d + 0x14));
    found->colour_g = *((unsigned char *) (d + 0x15));
    found->colour_b = *((unsigned char *) (d + 0x16));
    found->colour_a = *((unsigned char *) (d + 0x18));
    if (creature->kind == 0x05)
    {
      found->print_effect = footprint_effect_player;
    }
    else
      if (creature->type == 3)
    {
      found->print_effect = footprint_effect_type3;
    }
    else
      if (creature->type == 0x19)
    {
      found->print_effect = footprint_effect_type19;
    }
    else
      if (creature->type == 0x1a)
    {
      found->print_effect = footprint_effect_type1a;
    }
    else
    {
      found->print_effect = 0;
    }
    now = level_update_counter;
    if (!found->print_effect)
    {
      found->in_use = 0;
      found->field_1bb0 = 0;
      return 0;
    }
    one = 1;
    found->print_effect_value = *found->print_effect;
    found->claimed_at = now;
    found->field_1bb0 = one;
    found->field_1b9c = 0;
    found->field_1ba0 = 0;
  }
  found->in_use = 1;
  return found;
}
