/* actor_build_model_instance: decomp-permuter's try (2026-11-22): 4 words differ from the original's, where src/actor_build_model_instance.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void actor_build_model_instance(Actor *actor, void *clump)
{
  long new_var4;
  MatrixCopy *new_var3;
  long new_var5;
  RwV3d start;
  MatrixCopy matrix;
  unsigned int new_var2;
  MatrixCopy *src;
  unsigned int class_flags;
  AnimState *new_var;
  if (actor->anim == 0)
  {
    actor->anim = anim_pool_alloc();
    memset(actor->anim, 0, 0x80);
    actor->anim->has_model_flag = 1;
    actor->anim->rate = 1.0f;
    actor->anim->root_scale = 1.0f;
  }
  if (actor->anim->clump != 0)
  {
    new_var = actor->anim;
    model_instance_free(new_var);
  }
  if (clump == 0)
  {
    return;
  }
  start.x = 0;
  start.y = 0;
  start.z = 0;
  if (actor->attach != 0)
  {
    src = (MatrixCopy *) path_point_position(actor->attach);
  }
  else
  {
    src = (MatrixCopy *) (&actor->right);
  }
  {
    long a;
    long b;
    a = (*src).w[0];
    matrix.w[0] = a;
    matrix.w[1] = (new_var3 = src)->w[1];
    b = new_var3->w[new_var2 = 2];
    matrix.w[2] = b;
    new_var5 = new_var3->w[3];
    a = new_var5;
    matrix.w[3] = a;
    new_var4 = new_var3->w[4];
    b = new_var4;
    matrix.w[4] = b;
    a = new_var3->w[5];
    matrix.w[5] = a;
    b = new_var3->w[6];
    matrix.w[6] = b;
    a = new_var3->w[7];
    matrix.w[7] = a;
  }
  new_var = actor->anim;
  class_flags = actor->class_flags;
  actor->model = 0;
  new_var->group = 0;
  actor->anim->clump = model_instance_bounds(new_var, &actor->field_110, clump, class_flags);
  anim_init_record(actor->anim, &start);
  anim_set_root_matrix(actor->anim, &matrix.matrix);
  if (actor->body == 0)
  {
    actor_create_body(actor);
  }
  else
  {
    actor_size_from_model(actor);
  }
}
