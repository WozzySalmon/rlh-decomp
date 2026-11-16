/* player_init: decomp-permuter's try (2026-11-16): 15 words differ from the original's, where src/player_init.c has 19.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void player_init(Player *p)
{
  Player *new_var2;
  NpcStats *stats;
  int *new_var;
  char *d = ((char *) p) + 0x168;
  int model;
  int data_model;
  player_init_clear_758 = 0;
  player_run_disabled = 0;
  new_var = &p->actor.model;
  model = *new_var;
  new_var2 = p;
  if (!p)
  {
  }
  data_model = *((int *) (d + 0));
  *((int *) (d + 0x74)) = 0;
  *((int *) (d + 0x7c)) = 0;
  if (model != data_model)
  {
    actor_change_model(&new_var2->actor, data_model);
  }
  data_model = 0;
  new_var2->state = 1;
  new_var2->actor.anim->state = 1;
  actor_set_controlled(&new_var2->actor);
  new_var2->actor.flags |= 0x800100;
  new_var2->actor.pre_update = player_build_input;
  do
  {
    asm volatile("" : : : "memory");
    stats = (NpcStats *) new_var2->stats;
    stats->start_health = *((unsigned short *) (d + 0x18));
  }
  while (data_model);
  stats->field_20 = *((float *) (d + 0x20));
  p->actor.flags2 |= 0x40;
  asm volatile("" : : : "memory");
  stats->field_02 = *((unsigned short *) (d + 0x1c));
  player_switch_lock = data_model;
  *((int *) (d + 0xc4)) = data_model;
  player_timer_764 = 0.0f;
  new_var2->health = *((unsigned short *) (d + 0x14));
  *((float *) (d + 0x60)) = 1.0f;
  breath_on = data_model;
  talk_owner = data_model;
  talk_next = data_model;
  shield_effect_attach(&new_var2->actor, model_first_atomic(p->actor.anim->clump), 0x80ffa0a0, 8, 0.03f, 0.2f);
}
