/* item_init: decomp-permuter's try (2026-11-16): 38 words differ from the original's, where src/item_init.c has 60.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int item_init(Actor *actor)
{
  ModelGroup *new_var;
  char *new_var2;
  Weapon *w = (Weapon *) actor;
  new_var2 = ((char *) actor) + 0x270;
  if (actor->model != w->model)
  {
    actor_change_model(actor, w->model);
  }
  if (w->model != 0)
  {
    RwBBox box;
    float *extent;
    float size;
    model_helper_box_from_clump(model_groups[actor->model].clump, &box);
    size = extent[1];
    new_var = &model_groups[actor->model];
    extent = (float *) (((char *) new_var) - 0x20);
    {
      size = extent[0];
    }
    if (size < extent[2])
    {
      size = extent[2];
    }
    w->pickup_size = size;
  }
  *((int *) new_var2) = 2;
  return 2;
}
