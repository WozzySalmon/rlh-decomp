/* actor_free_model: decomp-permuter's try (2026-11-13): 0 words differ from the original's, where src/actor_free_model.c has 2.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_free_model(Actor *actor)
{
  char *new_var;
  if (actor->body != 0)
  {
    body_pool_release(actor->body);
    actor->body = 0;
  }
  new_var = (char *) actor;
  if (actor->anim != 0)
  {
    if (actor->anim->clump != 0)
    {
      model_instance_free(actor->anim);
      actor->anim->has_model_flag = 0;
    }
    else
    {
      actor->anim->has_model_flag = 0;
    }
    if (actor || actor->anim)
    {
      actor->anim = 0;
    }
    else
    {
      actor->anim = 0;
    }
  }
  if ((*((struct ActorArmor **) (new_var + 0x268))) != 0)
  {
    ((ArmorSlot *) (*((struct ActorArmor **) (((char *) actor) + 0x268))))->in_use = 0;
    *((struct ActorArmor **) (((char *) actor) + 0x268)) = 0;
  }
}
