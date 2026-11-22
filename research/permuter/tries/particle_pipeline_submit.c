/* particle_pipeline_submit: decomp-permuter's try (2026-11-22): 6 words differ from the original's, where src/particle_pipeline_submit.c has 15.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void particle_pipeline_submit(DepthEntry *list, int count)
{
  PipelineStash *stash;
  PipelineStash *new_var;
  int clipper;
  RwMatrix *matrix;
  void *pipeline;
  int count_low;
  PipelineStash *vs;
  if (particle_matrix == 0)
  {
    RwMatrix *m = RwMatrixCreate();
    RwMatrix *vm = m;
    int flags;
    float zero;
    float one;
    particle_matrix = m;
 do { one = 1.0f; zero = 0.0f; flags = vm->flags; flags = flags | 0x20003; vm->at.z = one; vm->flags = flags; vm->up.y = one; vm->right.x = one; vm->up.x = zero; vm->right.z = zero; vm->right.y = zero; vm->at.y = zero; vm->at.x = zero; vm->up.z = zero; vm->pos.z = zero; vm->pos.y = zero; vm->pos.x = zero; } while (0);
  }
  if (((list == 0) || (count <= 0)) || (particle_pipeline == 0))
  {
    return;
  }
  stash = rw_im3d_get_stash();
  vs = stash;
  matrix = particle_matrix;
  pipeline = particle_pipeline;
  count_low = count & 0xffff;
  vs->vertices = list;
  vs->count = count;
  vs->unknown_0c = 0;
  new_var = vs;
  new_var->unknown_34 = 0;
  particle_submitted = list;
  vs->stride = 8;
  vs->matrix = matrix;
  vs->pipeline = pipeline;
  new_var->primitive = 3;
  stash->count_38 = count_low;
  clipper = true_tl_clipper;
  rwsky_select_true_tl_clipper(0);
  RxPipelineExecute(particle_pipeline, &stash->unknown_0c, 1);
  rwsky_select_true_tl_clipper(clipper);
}
