/* actor_free_model: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/actor_free_model.c had 2 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void actor_free_model(Actor *actor)
{
  if (actor->body != 0)
  {
    body_pool_release(actor->body);
    actor->body = 0;
  }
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
  if ((*((struct ActorArmor **) (((char *) actor) + 0x268))) != 0)
  {
    ((ArmorSlot *) (*((struct ActorArmor **) (((char *) actor) + 0x268))))->in_use = 0;
    *((struct ActorArmor **) (((char *) actor) + 0x268)) = 0;
  }
}
