/* player_init: decomp-permuter's try (2026-11-14): 16 words differ from the original's, where src/player_init.c has 19.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void player_init(Player *p)
{
  NpcStats *stats;
  int *new_var;
  char *d = ((char *) p) + 0x168;
  int model;
  int data_model;
  player_init_clear_758 = 0;
  player_run_disabled = 0;
  new_var = &p->actor.model;
  model = *new_var;
  data_model = *((int *) (d + 0));
  *((int *) (d + 0x74)) = 0;
  *((int *) (d + 0x7c)) = 0;
  if (model != data_model)
  {
    actor_change_model(&p->actor, data_model);
  }
  p->state = 1;
  p->actor.anim->state = 1;
  actor_set_controlled(&p->actor);
  p->actor.flags |= 0x800100;
  p->actor.pre_update = player_build_input;
  asm volatile("" : : : "memory");
 do { stats = (NpcStats *) p->stats; stats->start_health = *((unsigned short *) (d + 0x18)); } while (0);
  stats->field_20 = *((float *) (d + 0x20));
  p->actor.flags2 |= 0x40;
  asm volatile("" : : : "memory");
  stats->field_02 = *((unsigned short *) (d + 0x1c));
  player_switch_lock = 0;
  *((int *) (d + 0xc4)) = 0;
  player_timer_764 = 0.0f;
  p->health = *((unsigned short *) (d + 0x14));
  *((float *) (d + 0x60)) = 1.0f;
  breath_on = 0;
  talk_owner = 0;
  talk_next = 0;
  shield_effect_attach(&p->actor, model_first_atomic(p->actor.anim->clump), 0x80ffa0a0, 8, 0.03f, 0.2f);
}
