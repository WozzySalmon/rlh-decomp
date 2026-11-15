/* inventory_relink: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/inventory_relink.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void inventory_relink(void)
{
  int i;
  Weapon *w;
  ModelRecord *r;
  for (i = 0; i < 20; i++)
  {
    w = item_table[40 + i];
    if (((w != 0) && (w->actor.model != 0)) && (w->actor.anim != 0))
    {
      ;
      if ((&model_records[w->actor.model])->clump != 0)
      {
        actor_change_model(&w->actor, w->actor.model);
        player_weapon_attach((Player *) controlled_actor, w);
      }
      else
      {
        inventory_remove(w);
        actor_send_message(&w->actor, &w->actor, 18, 0, 0);
      }
    }
  }

  for (i = 0; i < 40; i++)
  {
    w = item_table[i];
    if (((w != 0) && (w->actor.model != 0)) && (w->actor.anim != 0))
    {
      r = &model_records[w->actor.model];
      if (r->clump != 0)
      {
        actor_change_model(&w->actor, w->actor.model);
        player_weapon_attach((Player *) controlled_actor, w);
      }
      else
      {
        inventory_remove(w);
        actor_send_message(&w->actor, &w->actor, 18, 0, 0);
      }
    }
  }

}
