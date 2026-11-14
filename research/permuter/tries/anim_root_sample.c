/* anim_root_sample: decomp-permuter's try (2026-11-14): 8 words differ from the original's, where src/anim_root_sample.c has 10.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_root_sample(AnimState *anim)
{
  RwMatrix m;
  char *frame;
  RwV3d *new_var;
  if (anim->instance || anim->interp)
  {
    void *hier = anim->interp;
    if (anim->instance)
    {
      hier = anim_hierarchy(anim);
    }
    if (hier)
    {
      RpHAnimHierarchyUpdateMatrices(hier);
    }
  }
  frame = anim->root_frame;
  RwMatrixMultiply(&m, frame + 0x10, (*((char **) (frame + 4))) + 0x10);
  new_var = &m.pos;
  anim->root_pos.x = (*new_var).x;
  anim->root_pos.y = (*new_var).y;
  do
  {
    anim->root_pos.z = (*new_var).z;
  }
  while (0);
}
